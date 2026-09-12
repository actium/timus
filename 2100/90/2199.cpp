#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

#include <climits>

struct Query {
    size_t index;
    size_t lb;
    size_t ub;
};

using Set = std::set<std::pair<int, size_t>>;

struct State {
    size_t i = 0;
    size_t j = 0;
    int v = INT_MAX;
};

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n, q;
    std::cin >> n >> q;

    std::vector<int> ds(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> ds[i];

    std::vector<Query> qs(q);
    for (size_t i = 0; i < q; ++i) {
        unsigned lb, ub;
        std::cin >> lb >> ub;

        qs[i] = { i, lb-1, ub-1 };
    }

    size_t block_size = 1;
    while (block_size * block_size < n)
        ++block_size;

    std::sort(qs.begin(), qs.end(), [block_size](const Query& lhs, const Query& rhs) {
        const auto lb = lhs.lb / block_size, rb = rhs.lb / block_size;
        return lb != rb ? lb < rb : lhs.ub < rhs.ub;
    });

    const auto check = [&](const Set& w, size_t x, State& best) {
        auto it = w.lower_bound(std::make_pair(-ds[x], 0));
        if (it != w.end()) {
            const auto v = std::abs(ds[x] + it->first);
            if (v < best.v) {
                best.i = x;
                best.j = it->second;
                best.v = v;
            }
        }
        if (it != w.begin()) {
            const auto v = std::abs(ds[x] + (--it)->first);
            if (v < best.v) {
                best.i = x;
                best.j = it->second;
                best.v = v;
            }
        }
    };

    std::vector<std::pair<unsigned, unsigned>> vs(q);
    for (size_t i = 0; i < q; ) {
        const size_t b = qs[i].lb / block_size, e = std::min((b + 1) * block_size, n);

        std::pair<Set, State> base;
        for (size_t x = e; i < q && qs[i].lb / block_size == b; ++i) {
            const auto& query = qs[i];
            for ( ; x <= query.ub; ++x) {
                check(base.first, x, base.second);
                base.first.emplace(ds[x], x);
            }

            std::pair<Set, State> temp;
            temp.second = base.second;
            for (size_t j = query.lb, ub = std::min(query.ub + 1, e); j < ub; ++j) {
                check(base.first, j, temp.second);
                check(temp.first, j, temp.second);
                temp.first.emplace(ds[j], j);
            }

            vs[query.index] = std::make_pair(1 + temp.second.i, 1 + temp.second.j);
        }
    }

    for (size_t i = 0; i < q; ++i)
        std::cout << vs[i].first << ' ' << vs[i].second << '\n';

    return 0;
}
