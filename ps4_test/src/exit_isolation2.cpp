#include <cstdio>
#include <numeric>
#include <span>
#include <vector>

int main() {
    const std::vector<int> values{2, 3, 5, 7};
    const std::span<const int> view{values};
    const int sum = std::accumulate(view.begin(), view.end(), 0);

    std::puts("OpenOrbis C++20 smoke test");

    volatile unsigned spin = sum == 17 ? 0U : 1U;
    for (;;) {
        spin = spin + 1U;
    }
}
