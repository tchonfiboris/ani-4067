#include <iostream>

namespace {

long long abs_ll(long long v) {
    return (v < 0) ? -v : v;
}

long long compute_step(long long ecart) {
    if (ecart == 0) {
        return 0;
    }
    long long step = ecart / 2; // tronqué vers zéro en C++
    if (step == 0) {
        step = (ecart > 0) ? 1 : -1;
    }
    return step;
}

} // namespace

int main() {
    long long A, T;
    int K;
    if (!(std::cin >> A >> T >> K)) {
        return 0;
    }

    long long lacetM = 0;
    long long ecartM = A - lacetM;

    long long lacetT = 0;
    long long ecartT = A;

    bool luM = (abs_ll(ecartM) <= T);
    long long essai_luM = luM ? 0 : -1;

    bool luT = (abs_ll(ecartT) <= T);
    long long essai_luT = luT ? 0 : -1;

    // Essai 0 : aucun mouvement
    std::cout << 0 << " " << lacetM << " " << ecartM << " "
              << lacetT << " " << ecartT << "\n";

    // Essais 1 à K
    for (long long t = 1; t <= K; ++t) {
        const long long stepM = compute_step(ecartM);
        lacetM += stepM;
        ecartM = A - lacetM;

        const long long stepT = compute_step(ecartT);
        lacetT += stepT;
        ecartT = A; // ancré à la tête : l'écart reste constant

        if (!luM && abs_ll(ecartM) <= T) {
            luM = true;
            essai_luM = t;
        }

        if (!luT && abs_ll(ecartT) <= T) {
            luT = true;
            essai_luT = t;
        }

        std::cout << t << " " << lacetM << " " << ecartM << " "
                  << lacetT << " " << ecartT << "\n";
    }

    if (luM) {
        std::cout << "MONDE LU " << essai_luM << "\n";
    } else {
        std::cout << "MONDE JAMAIS\n";
    }

    if (luT) {
        std::cout << "TETE LU " << essai_luT << "\n";
    } else {
        std::cout << "TETE JAMAIS\n";
    }

    return 0;
}