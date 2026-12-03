#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long v, dt, t;
    if (!(std::cin >> v >> dt >> t)) {
        return 0;
    }

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long attendue = t * v * dt;
    std::cout << "ATTENDUE " << attendue << std::endl;

    long long fausses = 0;

    for (long long i = 1; i <= n; ++i) {
        long long e, k;
        std::string d;
        std::cin >> e >> d >> k;

        long long u = (d == "DEDANS") ? e : 1;
        long long position = (t * u * v * dt) / k;

        std::string verdict;
        if (u == k) {
            verdict = "JUSTE";
        } else if (u > k) {
            verdict = "TROP_VITE";
            ++fausses;
        } else {
            verdict = "TROP_LENT";
            ++fausses;
        }

        std::cout << i << " MAJ " << u << " POSITION " << position << " " << verdict << std::endl;
    }

    std::cout << "FAUSSES " << fausses << std::endl;

    return 0;
}