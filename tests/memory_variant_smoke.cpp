#include "../TRG-Memory-Variant.h"
#include <cassert>
#include <string>

int main() {
    std::string error, block;
    assert(trg::memory::allocate(128, block, error));
    trg::memory::VariantValue value;

    assert(trg::memory::variantWrite(block, "word", "hello TRG", error));
    assert(trg::memory::variantRead(block, value, error));
    assert(value.type == "word" && value.value == "hello TRG");

    assert(trg::memory::variantWrite(block, "num", "42.125", error));
    assert(trg::memory::variantRead(block, value, error));
    assert(value.type == "num" && value.value == "42.125");

    assert(trg::memory::variantWrite(block, "toggle", "true", error));
    assert(trg::memory::variantRead(block, value, error));
    assert(value.type == "toggle" && value.value == "true");

    const std::string u256 = "115792089237316195423570985008687907853269984665640564039457584007913129639935";
    assert(trg::memory::variantWrite(block, "u256", u256, error));
    assert(trg::memory::variantRead(block, value, error));
    assert(value.type == "u256" && value.value == u256);

    assert(!trg::memory::variantWrite(block, "toggle", "yes", error));
    assert(!trg::memory::variantWrite(block, "u8", "256", error));
    assert(!trg::memory::variantWrite(block, "pointer", "0", error));

    std::string type;
    assert(trg::memory::variantType(block, type, error));
    assert(type == "u256");
    assert(trg::memory::release(block, error));
    return 0;
}
