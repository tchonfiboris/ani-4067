#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
    long long hx, hy, hz;
    long long sx, sy, sz;
    if (!(std::cin >> hx >> hy >> hz)) {
        return 0;
    }
    if (!(std::cin >> sx >> sy >> sz)) {
        return 0;
    }

    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "DIFFERENTES 0\n";
        return 0;
    }

    std::vector<long long> yaws(static_cast<size_t>(N));
    for (int i = 0; i < N; ++i) {
        std::cin >> yaws[static_cast<size_t>(i)];
    }

    constexpr double PI = 3.14159265358979323846;
    constexpr double DEG_TO_RAD = PI / 180.0;

    // Vecteur tête -> source en mètres
    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;

    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool same_pos = (dist == 0.0);

    const double att = same_pos ? 1.0 : ((dist > 1.0) ? (1.0 / dist) : 1.0);

    const long long first_yaw = yaws[0];
    std::set<std::pair<long long, long long>> distinct_pairs;

    for (int i = 0; i < N; ++i) {
        const long long lacet_lu = yaws[static_cast<size_t>(i)];
        const long long lacet_effectif = (mode == "FIGEE") ? first_yaw : lacet_lu;

        double g = 1.0;
        double d = 1.0;

        if (!same_pos) {
            const double rad = static_cast<double>(lacet_effectif) * DEG_TO_RAD;
            const double cos_l = std::cos(rad);
            const double sin_l = std::sin(rad);

            const double c = (vx * cos_l - vz * sin_l) / dist;
            g = att * (1.0 - c) * 0.5;
            d = att * (1.0 + c) * 0.5;
        }

        // Arrondi au millième le plus proche (en milli-unités entières)
        const long long g_milli = std::llround(g * 1000.0);
        const long long d_milli = std::llround(d * 1000.0);

        const double g_arr = static_cast<double>(g_milli) / 1000.0;
        const double d_arr = static_cast<double>(d_milli) / 1000.0;

        std::string cote;
        if (d_arr > 1.3 * g_arr) {
            cote = "DROITE";
        } else if (g_arr > 1.3 * d_arr) {
            cote = "GAUCHE";
        } else {
            cote = "INCERTAIN";
        }

        distinct_pairs.insert({g_milli, d_milli});

        std::cout << lacet_lu << " "
                  << std::fixed << std::setprecision(3) << g_arr << " " << d_arr << " "
                  << cote << "\n";
    }

    std::cout << "DIFFERENTES " << distinct_pairs.size() << "\n";

    return 0;
}