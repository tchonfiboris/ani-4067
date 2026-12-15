#include <cmath>
#include <iostream>

int main() {
    long long v, dz;
    if (!(std::cin >> v >> dz)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    constexpr double PI = 3.14159265358979323846;
    const long long dz_sq = dz * dz;
    const double m = static_cast<double>(dz) / 1000.0;

    double offset_x = 0.0;
    double offset_z = 0.0;
    double total_distance = 0.0;

    for (int i = 1; i <= N; ++i) {
        long long lacet_deg, tangage_deg, sx, sy, dt;
        std::cin >> lacet_deg >> tangage_deg >> sx >> sy >> dt;

        // 2. Test de la zone morte en entiers (sans racine carrée)
        const long long s_sq = sx * sx + sy * sy;
        if (s_sq < dz_sq) {
            std::cout << i << " " << std::llround(offset_x) << " "
                      << std::llround(offset_z) << " ZONE_MORTE\n";
            continue;
        }

        // 3. Calcul de l'avant projeté au sol (aplatissement)
        const double lacet_rad = static_cast<double>(lacet_deg) * PI / 180.0;
        const double tangage_rad = static_cast<double>(tangage_deg) * PI / 180.0;

        double fx = -std::sin(lacet_rad) * std::cos(tangage_rad);
        double fz = -std::cos(lacet_rad) * std::cos(tangage_rad);

        // 4. Garde-fou contre le regard vertical
        const double L = std::sqrt(fx * fx + fz * fz);
        if (L <= 0.0001) {
            std::cout << i << " " << std::llround(offset_x) << " "
                      << std::llround(offset_z) << " VERTICAL\n";
            continue;
        }

        // 5. Renormalisation de l'avant et calcul de la droite dans le plan horizontal
        fx /= L;
        fz /= L;
        const double rx = -fz;
        const double rz = fx;

        // 6. Retrait de la zone morte (mise à l'échelle) et longueur du pas
        const double s_norm = std::sqrt(static_cast<double>(s_sq));
        const double a = s_norm / 1000.0;
        const double u = (a - m) / (1.0 - m);
        const double d = static_cast<double>(v) * u * static_cast<double>(dt) / 1000.0;

        // 7. Direction normalisée du manche et calcul du déplacement
        const double nx = static_cast<double>(sx) / s_norm;
        const double ny = static_cast<double>(sy) / s_norm;

        const double px = (fx * ny + rx * nx) * d;
        const double pz = (fz * ny + rz * nx) * d;

        offset_x += px;
        offset_z += pz;

        // 9. Accumulation de la distance exacte parcourue
        total_distance += std::sqrt(px * px + pz * pz);

        // 8. Arrondi uniquement à l'affichage
        std::cout << i << " " << std::llround(offset_x) << " "
                  << std::llround(offset_z) << " MARCHE\n";
    }

    std::cout << "DISTANCE " << std::llround(total_distance) << "\n";

    return 0;
}