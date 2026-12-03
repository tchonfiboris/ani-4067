#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    if (n == 0) {
        std::cout << "AUCUNE MESURE" << std::endl;
        return 0;
    }

    std::vector<std::vector<long long>> colonnes(5, std::vector<long long>(n));
    const std::string noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 5; ++j) {
            std::cin >> colonnes[j][i];
        }
    }

    int idx_med = (n - 1) / 2;
    long long medianes[5];

    for (int j = 0; j < 5; ++j) {
        std::sort(colonnes[j].begin(), colonnes[j].end());
        medianes[j] = colonnes[j][idx_med];
        long long maxi = colonnes[j][n - 1];
        std::cout << noms[j] << " MEDIANE " << medianes[j] << " MAX " << maxi << std::endl;
    }

    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE" << std::endl;
    } else if (medianes[1] > medianes[0]) {
        std::cout << "LIMITE PROCESSEUR" << std::endl;
    } else {
        std::cout << "LIMITE EGALITE" << std::endl;
    }

    return 0;
}