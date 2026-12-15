#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    long long L, C;
    if (!(std::cin >> L >> C)) {
        return 0;
    }

    long long px, pz, nx, nz, h;
    if (!(std::cin >> px >> pz >> nx >> nz >> h)) {
        return 0;
    }

    int P;
    if (!(std::cin >> P)) {
        return 0;
    }

    if (P == 0) {
        std::cout << "LISIBLE 0 SUR 0\n";
        std::cout << "HAUTEUR_MIN AUCUNE\n";
        return 0;
    }

    constexpr double PI = 3.14159265358979323846;
    constexpr double DEG_TO_RAD = PI / 180.0;
    constexpr double RAD_TO_DEG = 180.0 / PI;
    constexpr long long MIN_DIST_SQ = 250000LL; // 500^2 mm^2

    const double D = static_cast<double>(L) / static_cast<double>(C);
    const double A_deg = 20.0 / D;
    const double tan_half_A = std::tan((A_deg * 0.5) * DEG_TO_RAD);
    const double h_d = static_cast<double>(h);

    long long lisibles_count = 0;
    bool has_valid_distance = false;
    double max_valid_distance = 0.0;

    for (int i = 1; i <= P; ++i) {
        long long x, z;
        std::cin >> x >> z;

        const long long vx = x - px;
        const long long vz = z - pz;

        // 2. Test du dos ou du plan du panneau par produit scalaire
        const long long dot = vx * nx + vz * nz;
        if (dot <= 0) {
            std::cout << i << " DOS\n";
            continue;
        }

        const long long dist_sq = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(dist_sq));

        // 3. Test de proximité (< 500 mm) en comparant les carrés en entiers
        if (dist_sq < MIN_DIST_SQ) {
            std::cout << i << " " << std::llround(d) << " TROP_PRES\n";
            continue;
        }

        // Position retenue pour HAUTEUR_MIN (ni DOS ni TROP_PRES)
        if (!has_valid_distance || d > max_valid_distance) {
            has_valid_distance = true;
            max_valid_distance = d;
        }

        // 4 & 5. Angle couvert, pixels couverts et verdict sur valeur non arrondie
        const double angle_deg = (2.0 * std::atan(h_d / (2.0 * d))) * RAD_TO_DEG;
        const double p = angle_deg * D;

        std::string verdict;
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            verdict = "LISIBLE";
            ++lisibles_count;
        }

        std::cout << i << " " << std::llround(d) << " "
                  << std::fixed << std::setprecision(1) << p << " "
                  << verdict << "\n";
    }

    std::cout << "LISIBLE " << lisibles_count << " SUR " << P << "\n";

    if (!has_valid_distance) {
        std::cout << "HAUTEUR_MIN AUCUNE\n";
    } else {
        const long long m = static_cast<long long>(std::ceil(2.0 * max_valid_distance * tan_half_A));
        std::cout << "HAUTEUR_MIN " << m << "\n";
    }

    return 0;
}