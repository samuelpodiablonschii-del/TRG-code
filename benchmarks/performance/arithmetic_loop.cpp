#include <cstdint>
#include <iostream>

int main() {
    volatile std::uint64_t total = 0;
    for (std::uint64_t i = 0; i < 1000000; ++i) total += i;
    std::cout << total << '\\n';
    return total == 499999500000ULL ? 0 : 1;
}
