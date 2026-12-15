#include <cmath>
#include <iostream>

int main() {
    long long v;
    int N;
    if (!(std::cin >> v >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    constexpr double PI = 3.14159265358979323846;
    const double v_d = static_cast<double>(v);

    long long count_plonge = 0;
    long long count_monte = 0;
    long long count_lent = 0;
    long long count_roule = 0;
    long long count_garde = 0;

    for (int i = 1; i <= N; ++i) {
        long long lacet_deg, tangage_deg, roulis_deg;
        std::cin >> lacet_deg >> tangage_deg >> roulis_deg;

        // 1. Conversion des degrés en radians en double
        const double yaw = static_cast<double>(lacet_deg) * PI / 180.0;
        const double pitch = static_cast<double>(tangage_deg) * PI / 180.0;
        const double roll = static_cast<double>(roulis_deg) * PI / 180.0;

        // 2 & 3. Avant de la tête et composante verticale de la droite
        const double cos_pitch = std::cos(pitch);
        const double sin_pitch = std::sin(pitch);
        const double fx = -cos_pitch * std::sin(yaw);
        const double fy = sin_pitch;
        const double fz = -cos_pitch * std::cos(yaw);
        const double ry = std::sin(roll) * cos_pitch;

        // 7. Garde-fou avant tout arrondi
        const double horiz_len = std::sqrt(fx * fx + fz * fz);
        const bool garde = (horiz_len <= 0.0001);

        // 4 & 5. Vitesses verticales / horizontales et arrondi au plus proche
        const long long vy = std::llround(v_d * fy);
        const long long h = std::llround(v_d * horiz_len);
        const long long ly = std::llround(v_d * ry);

        // 6. Évaluation des symptômes sur les valeurs arrondies
        const bool plonge = (vy < 0);
        const bool monte = (vy > 0);
        const bool lent = (h < v);
        const bool roule = (ly != 0);

        if (plonge) ++count_plonge;
        if (monte) ++count_monte;
        if (lent) ++count_lent;
        if (roule) ++count_roule;
        if (garde) ++count_garde;

        std::cout << i << " " << vy << " " << h << " " << ly;

        bool any_symptom = false;
        if (plonge) {
            std::cout << " PLONGE";
            any_symptom = true;
        }
        if (monte) {
            std::cout << " MONTE";
            any_symptom = true;
        }
        if (lent) {
            std::cout << " LENT";
            any_symptom = true;
        }
        if (roule) {
            std::cout << " ROULE";
            any_symptom = true;
        }
        if (garde) {
            std::cout << " GARDE";
            any_symptom = true;
        }
        if (!any_symptom) {
            std::cout << " AUCUNE";
        }
        std::cout << "\n";
    }

    std::cout << "PLONGE " << count_plonge
              << " MONTE " << count_monte
              << " LENT " << count_lent
              << " ROULE " << count_roule
              << " GARDE " << count_garde << "\n";

    return 0;
}