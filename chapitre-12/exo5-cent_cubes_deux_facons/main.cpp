#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long count;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long e, m, c;
    if (!(std::cin >> e >> m >> c)) {
        return 0;
    }

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUN GROUPE" << std::endl;
        std::cout << "UN_PAR_UN 0 CPU 0" << std::endl;
        std::cout << "INSTANCIE 0 CPU 0" << std::endl;
        std::cout << "GAIN 0" << std::endl;
        return 0;
    }

    std::vector<Groupe> groupes;
    std::unordered_map<std::string, std::size_t> index_par_cle;
    groupes.reserve(static_cast<std::size_t>(n));

    for (long long i = 0; i < n; ++i) {
        std::string maillage, materiau;
        std::cin >> maillage >> materiau;

        // Séparateur impossible dans un mot sans espace pour éviter toute collision
        std::string cle = maillage + "\x1f" + materiau;
        auto it = index_par_cle.find(cle);
        if (it == index_par_cle.end()) {
            index_par_cle[cle] = groupes.size();
            groupes.push_back({maillage, materiau, 1});
        } else {
            ++groupes[it->second].count;
        }
    }

    long long somme_k = 0;
    for (const Groupe& g : groupes) {
        long long k = (g.count + m - 1) / m; // Division entière arrondie au supérieur
        somme_k += k;
        std::cout << "GROUPE " << g.maillage << " " << g.materiau
                  << " " << g.count << " ORDRES " << k << std::endl;
    }

    long long o1 = e * n;
    long long x1 = o1 * c;

    long long o2 = e * somme_k;
    long long x2 = o2 * c;

    long long gain = x1 - x2;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << std::endl;
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << std::endl;
    std::cout << "GAIN " << gain << std::endl;

    return 0;
}