#include <iostream>

#include <cmath>

struct Point {
    int x;
    int y;
};

std::istream& operator >>(std::istream& input_stream, Point& point)
{
    return input_stream >> point.x >> point.y;
}

bool solve(const Point p[3], unsigned v)
{
    const auto check = [&](const Point& s, const Point& t) {
        const double dx = t.x - s.x, dy = t.y - s.y, d = std::hypot(dx, dy);
        return 10 * v * v >= 98 * (dy + d);
    };

    return check(p[1], p[2]) && check(p[2], p[1]) && check(p[1], p[0])
        || check(p[2], p[1]) && check(p[1], p[2]) && check(p[2], p[0]);
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    unsigned v;
    std::cin >> v;

    Point p[3];
    std::cin >> p[0] >> p[1] >> p[2];

    std::cout << (solve(p, v) ? "Yes" : "No") << '\n';

    return 0;
}
