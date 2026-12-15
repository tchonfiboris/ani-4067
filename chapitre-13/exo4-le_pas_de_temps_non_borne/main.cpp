#include <iostream>

int main() {
    long long v, B, D;
    if (!(std::cin >> v >> B >> D)) {
        return 0;
    }

    long long t0;
    int N;
    if (!(std::cin >> t0 >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long prev_t = t0;

    long long dist_sans = 0;
    long long max_saut_sans = 0;
    int img_saut_sans = 0; // 0 signifie AUCUNE

    long long dist_avec = 0;
    long long max_saut_avec = 0;
    int img_saut_avec = 0; // 0 signifie AUCUNE

    long long remplacements = 0;

    for (int i = 1; i <= N; ++i) {
        long long t, p;
        std::cin >> t >> p;

        const long long dt_raw = t - prev_t;
        prev_t = t;

        // Sans borne
        const long long move_sans = v * dt_raw * p;
        dist_sans += move_sans;
        const long long abs_sans = (move_sans < 0) ? -move_sans : move_sans;
        if (abs_sans > max_saut_sans) {
            max_saut_sans = abs_sans;
            img_saut_sans = i;
        }

        // Avec borne : pas négatif (< 0) ou strictement supérieur à B (> B) -> remplacé par D
        long long dt_borne = dt_raw;
        if (dt_raw < 0 || dt_raw > B) {
            dt_borne = D;
            ++remplacements;
        }

        const long long move_avec = v * dt_borne * p;
        dist_avec += move_avec;
        const long long abs_avec = (move_avec < 0) ? -move_avec : move_avec;
        if (abs_avec > max_saut_avec) {
            max_saut_avec = abs_avec;
            img_saut_avec = i;
        }
    }

    std::cout << "SANS_BORNE DISTANCE " << dist_sans << " SAUT " << max_saut_sans << " IMAGE ";
    if (max_saut_sans == 0 || img_saut_sans == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << img_saut_sans << "\n";
    }

    std::cout << "AVEC_BORNE DISTANCE " << dist_avec << " SAUT " << max_saut_avec << " IMAGE ";
    if (max_saut_avec == 0 || img_saut_avec == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << img_saut_avec << "\n";
    }

    std::cout << "REMPLACES " << remplacements << "\n";

    return 0;
}