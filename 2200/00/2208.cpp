#include <iostream>
#include <set>
#include <vector>

constexpr unsigned oo = ~0u;

struct Sieve {
    const unsigned upper_bound;

    std::vector<unsigned> spf_table;
    std::vector<unsigned> primes;

    explicit Sieve(unsigned upper_bound)
        : upper_bound(upper_bound)
        , spf_table(1 + upper_bound, oo)
    {
        for (unsigned i = 2; i <= upper_bound; ++i) {
            if (spf_table[i] == oo) {
                spf_table[i] = primes.size();
                primes.push_back(i);
            }

            const unsigned x = spf_table[i];

            for (size_t j = 0; j <= x && i * primes[j] <= upper_bound; ++j)
                spf_table[i * primes[j]] = j;
        }
    }

    template <typename F>
    void factorize(unsigned x, F&& handle) const
    {
        while (x != 1) {
            const unsigned p = spf_table[x];
            handle(p);
            while (spf_table[x] == p)
                x /= primes[p];
        }
    }
};

const Sieve soe(1000000);

class SegmentTree {
    struct Node {
        unsigned p = oo;
        unsigned v = oo;

        static Node combine(const Node& lhs, const Node& rhs)
        {
            return lhs.v <= rhs.v ? lhs : rhs;
        }
    };

public:
    explicit SegmentTree(unsigned size)
        : size_(2 << (__builtin_clz(1) - __builtin_clz(size-1)))
        , nodes_(2 * size_)
    {}

    void update(unsigned point, unsigned value)
    {
        size_t i = size_ + point;
        nodes_[i] = { point, value };
        for (i >>= 1; i != 0; i >>= 1)
            nodes_[i] = Node::combine(nodes_[i<<1|0], nodes_[i<<1|1]);
    }

    Node query(unsigned range_begin, unsigned range_end) const
    {
        Node lhs, rhs;
        for (size_t i = size_ + range_begin, j = size_ + range_end; i < j; i >>= 1, j >>= 1) {
            if ((i & 1) != 0)
                lhs = Node::combine(lhs, nodes_[i++]);

            if ((j & 1) != 0)
                rhs = Node::combine(nodes_[--j], rhs);
        }
        return Node::combine(lhs, rhs);
    }

private:
    const unsigned size_;

    std::vector<Node> nodes_;

}; // class SegmentTree

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n, q;
    std::cin >> n >> q;

    std::vector<unsigned> a(n);
    for (size_t i = 0; i < n; ++i)
        std::cin >> a[i];
    
    const size_t m = soe.primes.size();

    std::vector<std::set<size_t>> index(m);
    for (size_t i = 0; i < n; ++i) {
        soe.factorize(a[i], [&](size_t pid) {
            index[pid].insert(i);
        });
    }

    const auto next = [&](size_t i) {
        size_t c = n;
        soe.factorize(a[i], [&](size_t pid) {
            const auto it = index[pid].upper_bound(i);
            if (it != index[pid].end())
                c = std::min(c, *it);
        });
        return c;
    };

    SegmentTree st(n);
    for (size_t i = 0; i < n; ++i)
        st.update(i, next(i));

    for (size_t i = 0; i < q; ++i) {
        unsigned t;
        std::cin >> t;

        if (t == 1) {
            unsigned l, r;
            std::cin >> l >> r;

            const auto [p, v] = st.query(l-1, r);
            if (v < r)
                std::cout << 1 + p << ' ' << 1 + v << '\n';
            else
                std::cout << -1 << '\n';
        } else {
            unsigned p, x;
            std::cin >> p >> x;

            --p;

            soe.factorize(a[p], [&](size_t pid) {
                auto& s = index[pid];

                const auto it = s.find(p);
                if (it != s.begin()) {
                    const size_t q = *std::prev(it);
                    s.erase(it);
                    st.update(q, next(q));
                } else {
                    s.erase(it);
                }
            });

            a[p] = x;

            soe.factorize(a[p], [&](size_t pid) {
                auto& s = index[pid];

                const auto it = s.insert(p).first;
                if (it != s.begin()) {
                    const size_t q = *std::prev(it);
                    st.update(q, next(q));
                }
            });

            st.update(p, next(p));
        }
    }

    return 0;
}
