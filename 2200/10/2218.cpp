#include <algorithm>
#include <iostream>
#include <vector>

using integer = long long;

struct Point {
    integer x;
    integer y;
};

bool operator <(const Point& lhs, const Point& rhs)
{
    return lhs.x != rhs.x ? lhs.x < rhs.x : lhs.y < rhs.y;
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n;
    std::cin >> n;

    std::vector<Point> u(n), v(n);
    for (size_t i = 0; i < n; ++i) {
        int x, y;
        std::cin >> x >> y;

        u[i] = { x + y, x };
        v[i] = { x - y, x };
    }

    std::sort(u.begin(), u.end());
    std::sort(v.begin(), v.end());

    const auto count = [&](const std::vector<Point>& v, integer lb, integer ub, integer d) -> unsigned {
        if (lb > ub)
            return 0;

        const auto it = std::lower_bound(v.begin(), v.end(), Point { d, lb });
        const auto jt = std::upper_bound(v.begin(), v.end(), Point { d, ub });
        return std::distance(it, jt);
    };

    size_t q;
    std::cin >> q;

    for (size_t i = 0; i < q; ++i) {
        integer x, y, d;
        std::cin >> x >> y >> d;

        unsigned k = 0;
        if (d == 0) {
            k += count(u, x, x, x + y);
        } else {
            k += count(u, x + 1, x + d, x + y + d);
            k += count(v, x - d + 1, x, x - y - d);
            k += count(u, x - d, x - 1, x + y - d);
            k += count(v, x, x + d - 1, x - y + d);
        }

        std::cout << k << '\n';
    }

    return 0;
}
