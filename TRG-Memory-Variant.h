#ifndef TRG_MEMORY_VARIANT_H
#define TRG_MEMORY_VARIANT_H

// Tagged, type-safe values stored inside TRG bounded memory allocations.
// Include after TRG-Memory.h. Payloads are length-prefixed and never coerced
// through double, so exact integer words (including i/u128 and i/u256) survive.
#include "TRG-Memory.h"

namespace trg::memory {
struct VariantValue {
    std::string type;
    std::string value;
};

inline constexpr std::size_t variantHeaderSize = 9;

inline bool isVariantType(const std::string& type) {
    return type == "word" || type == "num" || type == "toggle" ||
           type == "f32" || type == "f64" || isIntegerType(type);
}

inline bool validateVariantValue(const std::string& type, const std::string& value,
                                 std::string& error) {
    if (!isVariantType(type)) {
        error = "variant type must be word, num, toggle, f32, f64, or a fixed-width integer";
        return false;
    }
    if (type == "toggle") {
        if (value != "true" && value != "false") {
            error = "toggle variant value must be true or false";
            return false;
        }
        return true;
    }
    if (isIntegerType(type)) {
        std::vector<std::uint8_t> checked;
        return decimalToBytes(value, type, checked, error);
    }
    if (type == "num" || type == "f32" || type == "f64") {
        try {
            std::size_t used = 0;
            const double parsed = std::stod(value, &used);
            if (used != value.size() || !std::isfinite(parsed)) throw std::invalid_argument("number");
            if (type == "f32" && std::abs(parsed) > std::numeric_limits<float>::max())
                throw std::out_of_range("float");
        } catch (...) {
            error = "numeric variant value must be a finite, valid number";
            return false;
        }
    }
    return true;
}

// Store one tagged value at HANDLE. The allocation must contain 9 + payload
// bytes. Existing contents are replaced only after all validation succeeds.
inline bool variantWrite(const std::string& handle, const std::string& type,
                         const std::string& value, std::string& error) {
    if (!validateVariantValue(type, value, error)) return false;
    Block* block = nullptr;
    std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;

    std::vector<std::uint8_t> payload;
    if (isIntegerType(type)) {
        if (!decimalToBytes(value, type, payload, error)) return false;
    } else {
        payload.assign(value.begin(), value.end());
    }
    if (payload.size() > std::numeric_limits<std::uint32_t>::max()) {
        error = "variant payload is too large";
        return false;
    }
    if (variantHeaderSize + payload.size() > block->bytes.size() - position) {
        error = "variant write exceeds allocation bounds";
        return false;
    }

    std::uint8_t tag = 0;
    static const std::vector<std::string> tags = {
        "word", "num", "toggle", "f32", "f64",
        "u1", "u2", "u4", "u8", "u16", "u32", "u64", "u128", "u256",
        "i1", "i2", "i4", "i8", "i16", "i32", "i64", "i128", "i256"
    };
    const auto found = std::find(tags.begin(), tags.end(), type);
    if (found == tags.end()) { error = "unsupported variant tag"; return false; }
    tag = static_cast<std::uint8_t>(std::distance(tags.begin(), found) + 1);

    auto* out = block->bytes.data() + position;
    out[0] = tag;
    const std::uint32_t length = static_cast<std::uint32_t>(payload.size());
    out[1] = static_cast<std::uint8_t>(length);
    out[2] = static_cast<std::uint8_t>(length >> 8);
    out[3] = static_cast<std::uint8_t>(length >> 16);
    out[4] = static_cast<std::uint8_t>(length >> 24);
    // Versioned header: bytes 5..8 are reserved and currently zero.
    std::fill(out + 5, out + variantHeaderSize, 0);
    if (!payload.empty()) std::memcpy(out + variantHeaderSize, payload.data(), payload.size());
    return true;
}

inline bool variantRead(const std::string& handle, VariantValue& result,
                        std::string& error) {
    Block* block = nullptr;
    std::size_t position = 0;
    if (!locate(handle, block, position, error)) return false;
    if (variantHeaderSize > block->bytes.size() - position) {
        error = "variant header exceeds allocation bounds";
        return false;
    }
    const auto* in = block->bytes.data() + position;
    const std::uint32_t length = static_cast<std::uint32_t>(in[1]) |
        (static_cast<std::uint32_t>(in[2]) << 8) |
        (static_cast<std::uint32_t>(in[3]) << 16) |
        (static_cast<std::uint32_t>(in[4]) << 24);
    if (length > block->bytes.size() - position - variantHeaderSize) {
        error = "variant payload exceeds allocation bounds";
        return false;
    }
    static const std::vector<std::string> tags = {
        "word", "num", "toggle", "f32", "f64",
        "u1", "u2", "u4", "u8", "u16", "u32", "u64", "u128", "u256",
        "i1", "i2", "i4", "i8", "i16", "i32", "i64", "i128", "i256"
    };
    if (in[0] == 0 || in[0] > tags.size()) {
        error = "variant contains an unknown type tag";
        return false;
    }
    VariantValue candidate;
    candidate.type = tags[in[0] - 1];
    const auto* payload = in + variantHeaderSize;
    if (isIntegerType(candidate.type)) {
        const auto expected = width(candidate.type);
        if (length != expected) { error = "variant integer payload has an invalid width"; return false; }
        candidate.value = bytesToDecimal(payload, integerBits(candidate.type),
                                         isSignedIntegerType(candidate.type));
    } else {
        candidate.value.assign(reinterpret_cast<const char*>(payload), length);
    }
    if (!validateVariantValue(candidate.type, candidate.value, error)) return false;
    result = std::move(candidate);
    return true;
}

inline bool variantType(const std::string& handle, std::string& type,
                        std::string& error) {
    VariantValue value;
    if (!variantRead(handle, value, error)) return false;
    type = std::move(value.type);
    return true;
}
} // namespace trg::memory
#endif
