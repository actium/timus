#include <iostream>

using integer = unsigned long long;

integer S(unsigned x)
{
    return x * integer(x + 1) / 2;
}

void test_case()
{
    unsigned n;
    std::cin >> n;

    struct {
        integer v;
        unsigned w;
        unsigned h;
    } best = {};

    for (unsigned x = n / 16 - 1; x <= n / 16; ++x) {
        for (unsigned d = (x == 0); d < 4; ++d) {
            const auto w = 4 * x + d, k = w / 2, q = (k + 3) / 2;
            
            const auto c = w + 2 + 6 * q + w % 2 * 3;
            if (c + 4 > n)
                continue;

            const auto h = (n - c) / 2;

            const integer v = 1ull * w * h + S(k) + S(k + w % 2);
            if (v > best.v)
                best = { v, w, h };
        }
    }

    std::cout << best.v << '\n';
    std::cout << best.w + 2 << ' ' << best.h + 1 << '\n';
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t t;
    std::cin >> t;

    while (t-- > 0)
        test_case();

    return 0;
}
