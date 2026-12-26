#include "../TRG-Memory-Variant.h"
#include <cassert>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::string error, block;
    assert(trg::memory::allocate(128, block, error));
    trg::memory::VariantValue value;

    const std::vector<std::pair<std::string, std::string>> cases = {
        {"word", "hello TRG"}, {"num", "42.125"}, {"toggle", "true"},
        {"f32", "3.5"}, {"f64", "-0.125"},
        {"u1", "1"}, {"u2", "3"}, {"u4", "15"}, {"u8", "255"},
        {"u16", "65535"}, {"u32", "4294967295"},
        {"u64", "18446744073709551615"},
        {"u128", "340282366920938463463374607431768211455"},
        {"u256", "115792089237316195423570985008687907853269984665640564039457584007913129639935"},
        {"i1", "-1"}, {"i2", "-2"}, {"i4", "-8"}, {"i8", "-128"},
        {"i16", "-32768"}, {"i32", "-2147483648"},
        {"i64", "-9223372036854775808"},
        {"i128", "-170141183460469231731687303715884105728"},
        {"i256", "-57896044618658097711785492504343953926634992332820282019728792003956564819968"}
    };

    for (const auto& item : cases) {
        assert(trg::memory::variantWrite(block, item.first, item.second, error));
        assert(trg::memory::variantRead(block, value, error));
        assert(value.type == item.first);
        assert(value.value == item.second);
    }

    // Invalid writes must not damage the previously stored value.
    assert(trg::memory::variantWrite(block, "u8", "255", error));
    assert(!trg::memory::variantWrite(block, "u8", "256", error));
    assert(trg::memory::variantRead(block, value, error));
    assert(value.type == "u8" && value.value == "255");

    assert(!trg::memory::variantWrite(block, "toggle", "yes", error));
    assert(!trg::memory::variantWrite(block, "u8", "-1", error));
    assert(!trg::memory::variantWrite(block, "i8", "128", error));
    assert(!trg::memory::variantWrite(block, "i8", "-129", error));
    assert(!trg::memory::variantWrite(block, "u256", "-1", error));
    assert(!trg::memory::variantWrite(block, "num", "nan", error));
    assert(!trg::memory::variantWrite(block, "num", "inf", error));
    assert(!trg::memory::variantWrite(block, "pointer", "0", error));

    // A write that does not fit must fail without changing the existing tag.
    std::string tiny;
    assert(trg::memory::allocate(9, tiny, error));
    assert(!trg::memory::variantWrite(tiny, "word", "x", error));
    assert(!trg::memory::variantRead(tiny, value, error));
    assert(trg::memory::release(tiny, error));

    std::string type;
    assert(trg::memory::variantType(block, type, error));
    assert(type == "u8");
    assert(trg::memory::release(block, error));
    assert(!trg::memory::variantRead(block, value, error));
    return 0;
}
