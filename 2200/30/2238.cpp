#include <iostream>
#include <vector>

using integer = unsigned long long;

constexpr integer alpha = 1000000007;

std::pair<integer, integer> hash(const std::vector<unsigned>& a, const std::vector<unsigned>& b, size_t x, size_t m)
{
    std::pair<integer, integer> h = { 0, b[x] };
    for (size_t i = 1; i < m; ++i) {
        const long long d = static_cast<int>(a[x+i]) - static_cast<int>(a[x+i-1]);
        h.first = h.first * alpha + d;
        h.second = h.second * alpha + b[x+i];
    }
    return h;
}

unsigned solve(const std::vector<unsigned>& a, const std::vector<unsigned>& b, unsigned l, unsigned r)
{
    const size_t n = a.size(), m = r - l + 1;

    integer p = 1;
    for (unsigned i = 2; i < m; ++i)
        p *= alpha;

    unsigned k = 0;
    {
        std::pair<integer, integer> x = hash(a, b, l-1, m), q = hash(a, b, 0, m);
        k += (q == x);
    
        for (size_t i = m; i < n; ++i) {
            q.first -= p * (static_cast<int>(a[i-m+1]) - static_cast<int>(a[i-m]));
            q.second -= p * alpha * b[i-m];
    
            q.first *= alpha;
            q.second *= alpha;
    
            q.first += static_cast<int>(a[i]) - static_cast<int>(a[i-1]);
            q.second += b[i];
    
            k += (q == x);
        }
    }
    return k;
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n;
    std::cin >> n;

    std::vector<unsigned> a(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> a[i];

    std::vector<unsigned> b(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> b[i];

    unsigned l, r;
    std::cin >> l >> r;

    std::cout << solve(a, b, l, r) << '\n';

    return 0;
}
