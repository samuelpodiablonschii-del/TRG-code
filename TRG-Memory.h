#ifndef TRG_MEMORY_H
#define TRG_MEMORY_H

// TRG memory library: bounded, explicitly managed native byte allocations.
// Handles are opaque capabilities; offsets and every access are bounds-checked.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trg::memory {
struct Block { std::vector<std::uint8_t> bytes; };
inline std::unordered_map<std::uint64_t, Block> blocks;
inline std::uint64_t nextId = 1;
inline std::size_t totalBytes = 0;
inline constexpr std::size_t maxTotalBytes = 268435456u;

inline bool parse(const std::string& handle, std::uint64_t& id, std::size_t& offset) {
    if (handle.rfind("mem_", 0) != 0) return false;
    const auto split = handle.find('_', 4);
    if (split == std::string::npos) return false;
    try {
        std::size_t usedId = 0, usedOffset = 0;
        const auto parsedId = std::stoull(handle.substr(4, split - 4), &usedId);
        const auto parsedOffset = std::stoull(handle.substr(split + 1), &usedOffset);
        if (usedId != split - 4 || usedOffset != handle.size() - split - 1 ||
            parsedOffset > std::numeric_limits<std::size_t>::max()) return false;
        id = parsedId; offset = static_cast<std::size_t>(parsedOffset);
        return true;
    } catch (...) { return false; }
}
inline std::string make(std::uint64_t id, std::size_t offset) {
    return "mem_" + std::to_string(id) + "_" + std::to_string(offset);
}
inline bool locate(const std::string& handle, Block*& block, std::size_t& offset, std::string& error) {
    std::uint64_t id = 0;
    if (!parse(handle, id, offset)) { error = "invalid memory handle"; return false; }
    auto it = blocks.find(id);
    if (it == blocks.end()) { error = "memory handle is freed or no longer valid"; return false; }
    if (offset > it->second.bytes.size()) { error = "memory offset is outside the allocation"; return false; }
    block = &it->second;
    return true;
}
inline bool allocate(std::size_t size, std::string& handle, std::string& error) {
    if (!size || size > 67108864u || size > maxTotalBytes - totalBytes) { error = "allocation exceeds the 64 MiB per-block or 256 MiB total memory limit"; return false; }
    if (!nextId) { error = "memory allocation handle space exhausted"; return false; }
    try {
        const auto id = nextId++;
        Block block; block.bytes.assign(size, 0);
        blocks.emplace(id, std::move(block));
        totalBytes += size;
        handle = make(id, 0); return true;
    } catch (...) { error = "memory allocation failed"; return false; }
}
inline bool release(const std::string& handle, std::string& error) {
    std::uint64_t id = 0; std::size_t offset = 0;
    if (!parse(handle, id, offset) || offset != 0) { error = "free requires the original allocation handle"; return false; }
    auto it = blocks.find(id);
    if (it == blocks.end()) { error = "memory handle is already freed or invalid"; return false; }
    totalBytes -= it->second.bytes.size();
    blocks.erase(it);
    return true;
}
inline bool resize(const std::string& handle, std::size_t size, std::string& result, std::string& error) {
    std::uint64_t id = 0; std::size_t offset = 0;
    if (!parse(handle, id, offset) || offset != 0) { error = "resize requires the original allocation handle"; return false; }
    auto it = blocks.find(id);
    if (it == blocks.end()) { error = "memory handle is freed or invalid"; return false; }
    if (!size || size > 67108864u || size > maxTotalBytes - (totalBytes - it->second.bytes.size())) {
        error = "resize exceeds the 64 MiB per-block or 256 MiB total memory limit"; return false;
    }
    try {
        const std::size_t previous = it->second.bytes.size();
        it->second.bytes.resize(size, 0);
        totalBytes = totalBytes - previous + size;
        result = make(id, 0);
        return true;
    } catch (...) { error = "memory resize failed"; return false; }
}
inline bool offset(const std::string& handle, std::size_t amount, std::string& result, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (amount > block->bytes.size() - position) { error = "pointer arithmetic exceeds the allocation"; return false; }
    std::uint64_t id = 0; std::size_t ignored = 0; parse(handle, id, ignored);
    result = make(id, position + amount); return true;
}
inline bool remaining(const std::string& handle, std::size_t& size, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    size = block->bytes.size() - position; return true;
}
inline bool address(const std::string& handle, std::uintptr_t& value, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    value = reinterpret_cast<std::uintptr_t>(block->bytes.data() + position); return true;
}
inline std::size_t integerBits(const std::string& type) {
    if (type == "u1" || type == "i1") return 1;
    if (type == "u2" || type == "i2") return 2;
    if (type == "u4" || type == "i4") return 4;
    if (type == "u8" || type == "i8") return 8;
    if (type == "u16" || type == "i16") return 16;
    if (type == "u32" || type == "i32") return 32;
    if (type == "u64" || type == "i64") return 64;
    if (type == "u128" || type == "i128") return 128;
    if (type == "u256" || type == "i256") return 256;
    return 0;
}
inline bool isIntegerType(const std::string& type) { return integerBits(type) != 0; }
inline bool isSignedIntegerType(const std::string& type) {
    return !type.empty() && type.front() == 'i' && isIntegerType(type);
}
inline std::size_t width(const std::string& type) {
    const auto bits = integerBits(type);
    if (bits) return (bits + 7) / 8;
    if (type == "f32") return 4;
    if (type == "f64") return 8;
    return 0;
}
// Convert exact decimal integers to/from the memory library's native byte order.
// The byte-array implementation supports 256-bit values without compiler-specific
// __int128 types and therefore works on MSVC, MinGW, Android NDK and GCC/Clang.
inline bool decimalToBytes(const std::string& input, const std::string& type,
                           std::vector<std::uint8_t>& output, std::string& error) {
    const std::size_t bits = integerBits(type), count = (bits + 7) / 8;
    if (!bits) { error = "not an integer memory type"; return false; }
    const bool signedType = isSignedIntegerType(type);
    const bool negative = !input.empty() && input.front() == '-';
    const std::size_t first = negative ? 1 : 0;
    if (first == input.size() || (negative && !signedType) ||
        !std::all_of(input.begin() + static_cast<std::ptrdiff_t>(first), input.end(),
            [](unsigned char c) { return c >= '0' && c <= '9'; })) {
        error = "integer value must be a base-10 whole number"; return false;
    }
    output.assign(count, 0);
    for (std::size_t pos = first; pos < input.size(); ++pos) {
        unsigned carry = static_cast<unsigned>(input[pos] - '0');
        for (std::size_t i = 0; i < count; ++i) {
            const unsigned v = static_cast<unsigned>(output[i]) * 10u + carry;
            output[i] = static_cast<std::uint8_t>(v & 0xffu);
            carry = v >> 8u;
        }
        if (carry) { error = "integer is outside the selected memory type's range"; return false; }
    }
    const unsigned usedBits = static_cast<unsigned>(bits % 8);
    if (usedBits && (output.back() >> usedBits) != 0) {
        error = "integer is outside the selected memory type's range"; return false;
    }
    if (signedType) {
        const std::vector<std::uint8_t> zero(count, 0);
        const std::uint8_t signMask = static_cast<std::uint8_t>(1u << ((bits - 1) % 8));
        const bool magnitudeIsZero = output == zero;
        if (!negative && (output[(bits - 1) / 8] & signMask)) {
            error = "integer is outside the selected memory type's range"; return false;
        }
        if (negative && !magnitudeIsZero) {
            std::vector<std::uint8_t> limit(count, 0);
            limit[(bits - 1) / 8] = signMask;
            if (std::lexicographical_compare(limit.rbegin(), limit.rend(), output.rbegin(), output.rend())) {
                error = "integer is outside the selected memory type's range"; return false;
            }
        }
        if (negative && !magnitudeIsZero) {
            for (auto& b : output) b = static_cast<std::uint8_t>(~b);
            unsigned carry = 1;
            for (auto& b : output) { const unsigned v = static_cast<unsigned>(b) + carry; b = static_cast<std::uint8_t>(v); carry = v >> 8u; }
            if (usedBits) output.back() &= static_cast<std::uint8_t>((1u << usedBits) - 1u);
        }
    }
    // Existing memory scalar formats use host-native byte order.
    const std::uint16_t endianProbe = 1;
    if (*reinterpret_cast<const std::uint8_t*>(&endianProbe) == 0) std::reverse(output.begin(), output.end());
    return true;
}
inline std::string bytesToDecimal(const std::uint8_t* data, std::size_t bits, bool signedType) {
    const std::size_t count = (bits + 7) / 8;
    std::vector<std::uint8_t> magnitude(data, data + count);
    const std::uint16_t endianProbe = 1;
    if (*reinterpret_cast<const std::uint8_t*>(&endianProbe) == 0) std::reverse(magnitude.begin(), magnitude.end());
    if (bits % 8) magnitude.back() &= static_cast<std::uint8_t>((1u << (bits % 8)) - 1u);
    const bool negative = signedType && ((magnitude[(bits - 1) / 8] >> ((bits - 1) % 8)) & 1u);
    if (negative) {
        for (auto& b : magnitude) b = static_cast<std::uint8_t>(~b);
        unsigned carry = 1;
        for (auto& b : magnitude) { const unsigned v = static_cast<unsigned>(b) + carry; b = static_cast<std::uint8_t>(v); carry = v >> 8u; }
        if (bits % 8) magnitude.back() &= static_cast<std::uint8_t>((1u << (bits % 8)) - 1u);
    }
    std::string digits;
    do {
        unsigned remainder = 0;
        for (std::size_t i = magnitude.size(); i-- > 0;) {
            const unsigned value = (remainder << 8u) | magnitude[i];
            magnitude[i] = static_cast<std::uint8_t>(value / 10u);
            remainder = value % 10u;
        }
        digits.push_back(static_cast<char>('0' + remainder));
    } while (std::any_of(magnitude.begin(), magnitude.end(), [](std::uint8_t b){return b != 0;}));
    if (negative) digits.push_back('-');
    std::reverse(digits.begin(), digits.end());
    return digits;
}
inline bool read(const std::string& handle, const std::string& type, double& value, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    const auto size = width(type);
    if (!size) { error = "memory type must be u8/u16/u32/u64, i8/i16/i32/i64, f32 or f64"; return false; }
    if (size > block->bytes.size() - position) { error = "memory read exceeds allocation bounds"; return false; }
    const auto* p = block->bytes.data() + position;
    if (isIntegerType(type)) {
        if (integerBits(type) > 32) { error = "wide integer reads require the exact decimal-string overload; do not convert through double"; return false; }
        value = std::stod(bytesToDecimal(p, integerBits(type), isSignedIntegerType(type)));
        return true;
    }
    if (type == "u8") { std::uint8_t v; std::memcpy(&v,p,1); value=v; }
    else if (type == "i8") { std::int8_t v; std::memcpy(&v,p,1); value=v; }
    else if (type == "u16") { std::uint16_t v; std::memcpy(&v,p,2); value=v; }
    else if (type == "i16") { std::int16_t v; std::memcpy(&v,p,2); value=v; }
    else if (type == "u32") { std::uint32_t v; std::memcpy(&v,p,4); value=v; }
    else if (type == "i32") { std::int32_t v; std::memcpy(&v,p,4); value=v; }
    else if (type == "f32") { float v; std::memcpy(&v,p,4); value=v; }
    else { double v; std::memcpy(&v,p,8); value=v; }
    if (!std::isfinite(value)) { error = "memory value is not a finite number"; return false; }
    return true;
}
inline bool write(const std::string& handle, const std::string& type, double value, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    const auto size = width(type);
    if (!size) { error = "memory type must be u8/u16/u32/u64, i8/i16/i32/i64, f32 or f64"; return false; }
    if (size > block->bytes.size() - position) { error = "memory write exceeds allocation bounds"; return false; }
    if (!std::isfinite(value)) { error = "memory write requires a finite number"; return false; }
    auto* p = block->bytes.data() + position;
    if (isIntegerType(type)) {
        if (integerBits(type) > 32) { error = "wide integer writes require the exact decimal-string overload; do not convert through double"; return false; }
        if (std::floor(value) != value || value < static_cast<double>(INT32_MIN) ||
            value > static_cast<double>(UINT32_MAX)) { error = "integer memory types require a whole value within range"; return false; }
        std::vector<std::uint8_t> bytes;
        if (!decimalToBytes(std::to_string(static_cast<std::int64_t>(value)), type, bytes, error)) return false;
        std::memcpy(p, bytes.data(), bytes.size());
        return true;
    }
    if (type == "u8" || type == "u16" || type == "u32" ||
        type == "i8" || type == "i16" || type == "i32") {
        if (std::floor(value) != value) { error = "integer memory types require whole numbers"; return false; }
        if (type == "u8") { if(value<0||value>UINT8_MAX) goto range; std::uint8_t v=static_cast<std::uint8_t>(value); std::memcpy(p,&v,1); }
        else if (type == "u16") { if(value<0||value>UINT16_MAX) goto range; std::uint16_t v=static_cast<std::uint16_t>(value); std::memcpy(p,&v,2); }
        else if (type == "u32") { if(value<0||value>UINT32_MAX) goto range; std::uint32_t v=static_cast<std::uint32_t>(value); std::memcpy(p,&v,4); }
        else if (type == "i8") { if(value<INT8_MIN||value>INT8_MAX) goto range; std::int8_t v=static_cast<std::int8_t>(value); std::memcpy(p,&v,1); }
        else if (type == "i16") { if(value<INT16_MIN||value>INT16_MAX) goto range; std::int16_t v=static_cast<std::int16_t>(value); std::memcpy(p,&v,2); }
        else if (type == "i32") { if(value<INT32_MIN||value>INT32_MAX) goto range; std::int32_t v=static_cast<std::int32_t>(value); std::memcpy(p,&v,4); }
        else { error = "unsupported integer memory type"; return false; }
    } else if (type == "f32") { if(std::abs(value)>std::numeric_limits<float>::max()) goto range; float v=static_cast<float>(value); std::memcpy(p,&v,4); }
    else { double v=value; std::memcpy(p,&v,8); }
    return true;
range:
    error = "value is outside the selected memory type's range"; return false;
}
// Exact integer accessors: 64-bit values never pass through floating point.
inline bool read(const std::string& handle, const std::string& type, std::uint64_t& value, std::string& error) {
    if (type != "u64") { error = "uint64_t reads require type u64"; return false; }
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (sizeof(value) > block->bytes.size() - position) { error = "memory read exceeds allocation bounds"; return false; }
    std::memcpy(&value, block->bytes.data() + position, sizeof(value));
    return true;
}
inline bool read(const std::string& handle, const std::string& type, std::int64_t& value, std::string& error) {
    if (type != "i64") { error = "int64_t reads require type i64"; return false; }
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (sizeof(value) > block->bytes.size() - position) { error = "memory read exceeds allocation bounds"; return false; }
    std::memcpy(&value, block->bytes.data() + position, sizeof(value));
    return true;
}
inline bool writeU64Exact(const std::string& handle, std::uint64_t value, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (sizeof(value) > block->bytes.size() - position) { error = "memory write exceeds allocation bounds"; return false; }
    std::memcpy(block->bytes.data() + position, &value, sizeof(value));
    return true;
}
inline bool writeI64Exact(const std::string& handle, std::int64_t value, std::string& error) {
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (sizeof(value) > block->bytes.size() - position) { error = "memory write exceeds allocation bounds"; return false; }
    std::memcpy(block->bytes.data() + position, &value, sizeof(value));
    return true;
}
// Integral overload keeps ordinary int literals unambiguous while preserving
// exact 64-bit values. Smaller integer types remain safe through binary64.
template <typename Integer, typename std::enable_if<
    std::is_integral<Integer>::value && !std::is_same<typename std::remove_cv<Integer>::type,bool>::value, int>::type = 0>
inline bool write(const std::string& handle, const std::string& type, Integer value, std::string& error) {
    if (type == "u64") {
        if constexpr (std::is_signed<Integer>::value) {
            if (value < 0) { error = "negative value is outside the u64 range"; return false; }
        }
        return writeU64Exact(handle, static_cast<std::uint64_t>(value), error);
    }
    if (type == "i64") {
        if constexpr (std::is_unsigned<Integer>::value) {
            if (value > static_cast<typename std::make_unsigned<std::int64_t>::type>(INT64_MAX)) {
                error = "value is outside the i64 range"; return false;
            }
        }
        return writeI64Exact(handle, static_cast<std::int64_t>(value), error);
    }
    return write(handle, type, static_cast<double>(value), error);
}
// Decimal-string bridge for language runtimes whose general numeric type is binary64.
inline bool read(const std::string& handle, const std::string& type, std::string& value, std::string& error) {
    if (!isIntegerType(type)) { error = "exact decimal-string reads require an integer memory type"; return false; }
    Block* block = nullptr; std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    const auto size = width(type);
    if (size > block->bytes.size() - position) { error = "memory read exceeds allocation bounds"; return false; }
    value = bytesToDecimal(block->bytes.data() + position, integerBits(type), isSignedIntegerType(type));
    return true;
}
inline bool write(const std::string& handle, const std::string& type, const std::string& decimal, std::string& error) {
    if (isIntegerType(type)) {
        std::vector<std::uint8_t> bytes;
        if (!decimalToBytes(decimal, type, bytes, error)) return false;
        Block* block = nullptr; std::size_t position = 0;
        if (!locate(handle, block, position, error)) return false;
        if (bytes.size() > block->bytes.size() - position) { error = "memory write exceeds allocation bounds"; return false; }
        std::memcpy(block->bytes.data() + position, bytes.data(), bytes.size());
        return true;
    }
    try {
        std::size_t used=0;
        if (type == "u64") {
            if (decimal.empty() || !std::all_of(decimal.begin(),decimal.end(),[](unsigned char c){return c>='0'&&c<='9';}))
                throw std::invalid_argument("unsigned value must contain decimal digits only");
            const auto value=std::stoull(decimal,&used,10);
            if (used!=decimal.size()) throw std::invalid_argument("trailing characters");
            return writeU64Exact(handle,static_cast<std::uint64_t>(value),error);
        }
        if (type == "i64") {
            const std::size_t first=(decimal.size()&&decimal.front()=='-')?1:0;
            if (first==decimal.size() || !std::all_of(decimal.begin()+static_cast<std::ptrdiff_t>(first),decimal.end(),[](unsigned char c){return c>='0'&&c<='9';}))
                throw std::invalid_argument("signed value must contain decimal digits only");
            const auto value=std::stoll(decimal,&used,10);
            if (used!=decimal.size()) throw std::invalid_argument("trailing characters");
            return writeI64Exact(handle,static_cast<std::int64_t>(value),error);
        }
    } catch (...) { error = "value is outside the exact " + type + " integer range or is not a decimal integer"; return false; }
    error = "exact decimal-string writes are available only for u64 and i64";
    return false;
}
inline bool copy(const std::string& source, const std::string& destination, std::size_t size, std::string& error) {
    Block *src=nullptr,*dst=nullptr; std::size_t so=0,doff=0;
    if (!locate(source,src,so,error)||!locate(destination,dst,doff,error)) return false;
    if (size > src->bytes.size()-so || size > dst->bytes.size()-doff) { error="memory copy exceeds allocation bounds"; return false; }
    std::memmove(dst->bytes.data()+doff,src->bytes.data()+so,size); return true;
}
} // namespace trg::memory
#endif
