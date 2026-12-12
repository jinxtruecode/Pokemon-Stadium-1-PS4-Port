#include <array>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <span>

int main() {
    const std::array<int, 4> values{2, 3, 5, 7};
    const std::span<const int> view{values};
    const int sum = std::accumulate(view.begin(), view.end(), 0);

    std::puts("OpenOrbis C++20 smoke test");

    volatile std::uint32_t spin = sum == 17 ? 0U : 1U;
    for (;;) {
        spin = static_cast<std::uint32_t>(spin + 1U);
    }
}
