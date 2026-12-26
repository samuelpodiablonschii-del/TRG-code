#include "../TRG-Memory.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <string>

int main() {
    std::string error, block, shifted, duplicate;
    assert(trg::memory::allocate(16, block, error));
    assert(trg::memory::write(block, "u32", 305419896.0, error));
    double value = 0;
    assert(trg::memory::read(block, "u32", value, error));
    assert(value == 305419896.0);

    std::size_t remaining = 0;
    assert(trg::memory::resize(block, 32, block, error));
    assert(trg::memory::remaining(block, remaining, error));
    assert(remaining == 32);

    assert(trg::memory::offset(block, 4, shifted, error));
    assert(trg::memory::write(shifted, "u8", 255.0, error));
    assert(trg::memory::read(shifted, "u8", value, error));
    assert(value == 255.0);

    // Full-width integer values must survive without binary64 conversion.
    std::uint64_t unsignedValue = 0;
    assert(trg::memory::write(block, "u64", UINT64_MAX, error));
    assert(trg::memory::read(block, "u64", unsignedValue, error));
    assert(unsignedValue == UINT64_MAX);
    std::string exactText;
    assert(trg::memory::read(block, "u64", exactText, error));
    assert(exactText == "18446744073709551615");
    std::int64_t signedValue = 0;
    assert(trg::memory::write(block, "i64", INT64_MIN, error));
    assert(trg::memory::read(block, "i64", signedValue, error));
    assert(signedValue == INT64_MIN);
    assert(trg::memory::write(block, "i64", INT64_MAX, error));
    assert(trg::memory::read(block, "i64", signedValue, error));
    assert(signedValue == INT64_MAX);
    assert(trg::memory::write(block, "u64", std::string("18446744073709551615"), error));
    assert(!trg::memory::write(block, "u64", std::string("18446744073709551616"), error));
    assert(!trg::memory::write(block, "i64", std::string("9223372036854775808"), error));
    assert(!trg::memory::write(block, "i64", std::string("-9223372036854775809"), error));
    // Integral literals remain unambiguous for ordinary widths and are range-checked for i64/u64.
    assert(trg::memory::write(block, "u16", 123, error));
    assert(trg::memory::read(block, "u16", value, error));
    assert(value == 123.0);
    assert(!trg::memory::write(block, "i64", UINT64_MAX, error));
    assert(!trg::memory::write(block, "u64", INT64_MIN, error));
    assert(!trg::memory::write(block, "u64", 18446744073709551616.0, error));
    assert(!trg::memory::write(block, "i64", 9223372036854775808.0, error));
    assert(!trg::memory::read(block, "u64", value, error));
    assert(!trg::memory::read(block, "i64", value, error));

    // Exact 128-bit and 256-bit decimal access, including signed boundaries.
    assert(trg::memory::write(block, "u128", std::string("340282366920938463463374607431768211455"), error));
    assert(trg::memory::read(block, "u128", exactText, error));
    assert(exactText == "340282366920938463463374607431768211455");
    assert(trg::memory::write(block, "i128", std::string("-170141183460469231731687303715884105728"), error));
    assert(trg::memory::read(block, "i128", exactText, error));
    assert(exactText == "-170141183460469231731687303715884105728");
    assert(trg::memory::write(block, "u256", std::string("115792089237316195423570985008687907853269984665640564039457584007913129639935"), error));
    assert(trg::memory::read(block, "u256", exactText, error));
    assert(exactText == "115792089237316195423570985008687907853269984665640564039457584007913129639935");
    assert(!trg::memory::write(block, "u128", std::string("340282366920938463463374607431768211456"), error));
    assert(!trg::memory::write(block, "i128", std::string("170141183460469231731687303715884105728"), error));
    assert(!trg::memory::write(block, "u256", std::string("-1"), error));
    assert(trg::memory::write(block, "i1", std::string("-1"), error));
    assert(trg::memory::read(block, "i1", exactText, error));
    assert(exactText == "-1");
    assert(!trg::memory::write(block, "i1", std::string("1"), error));
    assert(trg::memory::write(block, "u4", std::string("15"), error));
    assert(trg::memory::read(block, "u4", exactText, error));
    assert(exactText == "15");

    assert(trg::memory::allocate(16, duplicate, error));
    assert(trg::memory::copy(shifted, duplicate, 1, error));
    assert(trg::memory::read(duplicate, "u8", value, error));
    assert(value == 255.0);

    assert(trg::memory::remaining(shifted, remaining, error));
    assert(remaining == 28);
    std::uintptr_t address = 0;
    assert(trg::memory::address(block, address, error));
    assert(address != 0);

    std::string one_past;
    assert(trg::memory::offset(block, 32, one_past, error));
    assert(!trg::memory::read(one_past, "u8", value, error));
    assert(!trg::memory::write(block, "u32", -1, error));
    assert(trg::memory::release(duplicate, error));
    assert(trg::memory::release(block, error));
    assert(!trg::memory::read(block, "u8", value, error));
    return 0;
}
