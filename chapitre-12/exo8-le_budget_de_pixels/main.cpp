#include <iostream>
#include <vector>
#include <string>

struct Configuration {
    std::string nom;
    long long debit;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE CONFIGURATION" << std::endl;
        return 0;
    }

    std::vector<Configuration> configs;
    configs.reserve(static_cast<std::size_t>(n));

    std::string plus_gourmand;
    long long max_debit = -1;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long w, h, y, f;
        std::cin >> nom >> w >> h >> y >> f;

        long long debit = w * h * y * f;
        configs.push_back({nom, debit});

        if (debit > max_debit) {
            max_debit = debit;
            plus_gourmand = nom;
        }
    }

    for (const Configuration& cfg : configs) {
        std::cout << cfg.nom << " DEBIT " << cfg.debit << std::endl;
    }

    long long premier_debit = configs[0].debit;
    for (const Configuration& cfg : configs) {
        long long rapport = (cfg.debit * 100) / premier_debit;
        std::cout << "RAPPORT " << cfg.nom << " " << rapport << std::endl;
    }

    std::cout << "PLUS_GOURMAND " << plus_gourmand << std::endl;

    return 0;
}