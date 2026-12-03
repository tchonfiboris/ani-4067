#include <iostream>
#include <string>

struct Poste {
    std::string nom;
    long long cout;
};

int main() {
    long long tout = 0;
    int n = 0;
    if (!(std::cin >> tout >> n)) {
        return 1;
    }

    const int MAX_POSTES = 1024;
    if (n < 0 || n > MAX_POSTES) {
        return 1;
    }

    Poste postes[MAX_POSTES];
    long long somme_couts = 0;

    for (int i = 0; i < n; ++i) {
        long long t = 0;
        if (!(std::cin >> postes[i].nom >> t)) {
            return 1;
        }
        postes[i].cout = tout - t;
        somme_couts += postes[i].cout;
    }

    // Tri par insertion décroissant : préserve l'ordre d'entrée en cas d'égalité
    for (int i = 1; i < n; ++i) {
        Poste cle = postes[i];
        int j = i - 1;
        while (j >= 0 && postes[j].cout < cle.cout) {
            postes[j + 1] = postes[j];
            --j;
        }
        postes[j + 1] = cle;
    }

    for (int i = 0; i < n; ++i) {
        std::cout << (i + 1) << ' ' << postes[i].nom << ' ' << postes[i].cout << '\n';
    }

    long long reste = tout - somme_couts;
    std::cout << "TOTAL " << somme_couts << '\n';
    std::cout << "RESTE " << reste << '\n';

    return 0;
}