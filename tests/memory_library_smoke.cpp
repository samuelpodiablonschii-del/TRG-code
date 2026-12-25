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

    assert(trg::memory::allocate(16, duplicate, error));
    assert(trg::memory::copy(shifted, duplicate, 1, error));
    assert(trg::memory::read(duplicate, "u8", value, error));
    assert(value == 255.0);

    assert(trg::memory::remaining(shifted, remaining, error));
    assert(remaining == 12);
    std::uintptr_t address = 0;
    assert(trg::memory::address(block, address, error));
    assert(address != 0);

    std::string one_past;
    assert(trg::memory::offset(block, 16, one_past, error));
    assert(!trg::memory::read(one_past, "u8", value, error));
    assert(!trg::memory::write(block, "u32", -1, error));
    assert(trg::memory::release(duplicate, error));
    assert(trg::memory::release(block, error));
    assert(!trg::memory::read(block, "u8", value, error));
    return 0;
}
