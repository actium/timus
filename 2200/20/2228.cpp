#include <iostream>
#include <vector>

struct Chest {
    unsigned t;
    unsigned x;
    unsigned y;
};

std::vector<std::vector<unsigned>> search(const std::vector<Chest>& cs, const std::vector<size_t>& q, unsigned c)
{
    const size_t m = q.size();

    std::vector<std::vector<unsigned>> t(1+m, std::vector<unsigned>(1+c));
    for (size_t i = 0; i < m; ++i) {
        t[i+1] = t[i];
        
        for (unsigned w = c, x = cs[q[i]].x; w >= x; --w) {
            if (w == x || t[i][w-x] != 0)
                t[i+1][w] = std::max(t[i+1][w], t[i][w-x] + cs[q[i]].y);
        }
    }
    return t;
}

std::vector<size_t> path(const std::vector<Chest>& cs, const std::vector<std::vector<unsigned>>& t, const std::vector<size_t>& q, unsigned c, unsigned d)
{
    const auto& r = t.back();
    
    unsigned w = 0;
    while (w < r.size() && (r[w] == 0 || d + r[w] < c))
        ++w;

    std::vector<size_t> p;
    if (w < r.size()) {
        for (size_t i = q.size(); i != 0; --i) {
            if (t[i][w] != t[i-1][w]) {
                p.push_back(q[i-1]);
                w -= cs[p.back()].x;
            }
        }
    }
    return p;
}

bool check(const std::vector<Chest>& cs, const std::vector<size_t> (& qs)[2], size_t k, unsigned c, unsigned d)
{
    if (qs[k^1].empty())
        return false;

    size_t z = qs[k^1][0];
    for (const size_t i : qs[k^1]) {
        if (cs[i].x < cs[z].x)
            z = i;
    }

    const auto t = search(cs, qs[k], c);

    auto p = path(cs, t, qs[k], cs[z].x, d);
    if (p.empty())
        return false;

    p.push_back(z);

    std::cout << "Happy Happy Happy" << '\n';
    std::cout << p.size() << '\n';
    for (const size_t i : p)
        std::cout << 1 + i << ' ';

    return true;
}

void solve(const std::vector<Chest>& cs, unsigned g, unsigned s)
{
    const size_t n = cs.size();

    std::vector<size_t> qs[2];
    for (size_t i = 0; i < n; ++i)
        qs[cs[i].t-1].push_back(i);

    if (!check(cs, qs, 0, g, s) && !check(cs, qs, 1, s, g))
        std::cout << "Still Bored" << '\n';
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n;
    std::cin >> n;

    unsigned g, s;
    std::cin >> g >> s;

    std::vector<Chest> cs(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> cs[i].t >> cs[i].x >> cs[i].y;

    solve(cs, g, s);

    return 0;
}
