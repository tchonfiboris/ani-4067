#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    long long L, C;
    if (!(std::cin >> L >> C)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "LISIBLES 0 SUR 0\n";
        return 0;
    }

    constexpr double PI = 3.14159265358979323846;
    constexpr double DEG_TO_RAD = PI / 180.0;
    constexpr double RAD_TO_DEG = 180.0 / PI;

    const double D = static_cast<double>(L) / static_cast<double>(C);
    const double A_deg = 20.0 / D;
    const double tan_half_A = std::tan((A_deg * 0.5) * DEG_TO_RAD);

    long long lisibles_count = 0;

    for (int i = 0; i < N; ++i) {
        long long h, d;
        std::cin >> h >> d;

        const double h_d = static_cast<double>(h);
        const double d_d = static_cast<double>(d);

        // Angle couvert en degrés, puis nombre de pixels couverts
        const double angle_rad = 2.0 * std::atan(h_d / (2.0 * d_d));
        const double angle_deg = angle_rad * RAD_TO_DEG;
        const double p = angle_deg * D;

        // Verdict jugé sur la valeur non arrondie de p
        std::string verdict;
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            verdict = "LISIBLE";
            ++lisibles_count;
        }

        // Hauteur minimale pour 20 pixels, arrondie à l'entier supérieur
        const double m_exact = 2.0 * d_d * tan_half_A;
        const long long m = static_cast<long long>(std::ceil(m_exact));

        std::cout << h << " " << d << " "
                  << std::fixed << std::setprecision(1) << p << " "
                  << verdict << " " << m << "\n";
    }

    std::cout << "LISIBLES " << lisibles_count << " SUR " << N << "\n";

    return 0;
}