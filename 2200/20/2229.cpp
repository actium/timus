#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::cin.tie(nullptr)->sync_with_stdio(false);

    size_t n;
    std::cin >> n;

    std::string s;
    std::cin >> s;

    std::vector<bool> t(n);
    {
        int b = 0, r = 0;
        for (size_t i = 0; i < n && b >= 0; ++i) {
            switch (s[i]) {
                case '?':
                    if (b > 0) {
                        --b;
                        ++r;
                    } else {
                        ++b;
                    }
                    break;

                case '(':
                    ++b;
                    break;

                case ')':
                    if (--b == -1 && r-- > 0)
                        b = 1;
                    break;
            }

            t[i] = (b == 0);
        }
    }

    size_t q;
    std::cin >> q;

    while (q-- != 0) {
        unsigned k;
        std::cin >> k;

        std::cout << (t[k-1] ? "YES" : "NO") << '\n';
    }

    return 0;
}
