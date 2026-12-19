#include <iostream>

unsigned min_prime_factor(unsigned x)
{
    for (unsigned p = 2; p * p <= x; ++p) {
        if (x % p == 0)
            return p;
    }
    return x;
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    unsigned n;
    std::cin >> n;

    unsigned p = n;
    while (min_prime_factor(p) != p)
        --p;

    unsigned k = 0;

    const auto check = [&](int x, int y) {
        if (y < n && k++ < n)
            std::cout << 1 + x << ' ' << 1 + y << '\n';
    };

    for (unsigned x = 0; k < n; ++x) {
        const unsigned y = x * x % p;
        check(x, y + 0);
        check(x, y + p);
    }

    return 0;
}
