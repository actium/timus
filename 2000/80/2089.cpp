#include <iostream>
#include <queue>
#include <vector>

void solve(const std::vector<std::pair<unsigned, unsigned>>& t, size_t k)
{
    const size_t n = t.size();

    std::vector<std::vector<std::pair<unsigned, unsigned>>> g(k);
    for (size_t i = 0; i < n; ++i) {
        const auto& [u, v] = t[i];
        g[u-1].emplace_back(v-1, i);
        g[v-1].emplace_back(u-1, i);
    }

    std::vector<size_t> d(k);
    for (size_t i = 0; i < k; ++i)
        d[i] = g[i].size();

    std::queue<size_t> q;
    for (size_t i = 0; i < k; ++i) {
        if (d[i] == 1)
            q.push(i);
    }

    std::vector<unsigned> x(n);
    while (!q.empty()) {
        const auto u = q.front();
        q.pop();

        for (const auto& [v, i] : g[u]) {
            if (x[i] != 0)
                continue;
            
            x[i] = 1 + u;

            --d[u];
            if (--d[v] == 1)
                q.push(v);

            break;
        }
    }

    for (size_t i = 0; i < k; ++i) {
        if (d[i] != 0 && d[i] != 2) {
            std::cout << "No" << '\n';
            return;
        }
    }

    for (size_t i = 0; i < n; ++i) {
        size_t p = i;
        for (unsigned u = t[p].first; x[p] == 0; u ^= t[p].first ^ t[p].second) {
            x[p] = u;
            for (const auto& [_, j] : g[u-1]) {
                if (x[j] == 0) {
                    p = j;
                    break;
                }
            }
        }
    }

    std::cout << "Yes" << '\n';
    for (size_t i = 0; i < n; ++i)
        std::cout << x[i] << '\n';
}

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n, k;
    std::cin >> n >> k;

    std::vector<std::pair<unsigned, unsigned>> t(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> t[i].first >> t[i].second;

    solve(t, k);

    return 0;
}
