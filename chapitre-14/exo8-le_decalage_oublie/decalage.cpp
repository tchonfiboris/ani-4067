#include <cmath>
#include <iostream>
#include <string>
#include <utility>

namespace {

int mod4(long long k) {
    int r = static_cast<int>(k % 4);
    if (r < 0) {
        r += 4;
    }
    return r;
}

std::pair<long long, long long> head_right(int k) {
    switch (k) {
        case 0:
            return {1, 0};
        case 1:
            return {0, -1};
        case 2:
            return {-1, 0};
        case 3:
        default:
            return {0, 1};
    }
}

std::string side_from_r(long long R) {
    if (R > 0) {
        return "DROITE";
    }
    if (R < 0) {
        return "GAUCHE";
    }
    return "AXE";
}

long long isqrt_floor(long long val) {
    if (val <= 0) {
        return 0;
    }
    return static_cast<long long>(std::floor(std::sqrt(static_cast<double>(val))));
}

long long abs_ll(long long v) {
    return (v < 0) ? -v : v;
}

} // namespace

int main() {
    long long sx, sz;
    if (!(std::cin >> sx >> sz)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    long long ox = 0;
    long long oz = 0;
    long long ecart_max = 0;

    for (int t = 1; t <= N; ++t) {
        long long hx, hz, k_raw, mx, mz;
        std::cin >> hx >> hz >> k_raw >> mx >> mz;

        // 4. Cumul du décalage de monde avant tout calcul
        ox += mx;
        oz += mz;

        const int k = mod4(k_raw);
        const auto [rx, rz] = head_right(k);

        // 5. Auditeur AVEC (tête + décalage) et auditeur SANS (tête seule)
        const long long avec_x = hx + ox;
        const long long avec_z = hz + oz;
        const long long vx_avec = sx - avec_x;
        const long long vz_avec = sz - avec_z;
        const long long dist_avec = isqrt_floor(vx_avec * vx_avec + vz_avec * vz_avec);
        const long long R_avec = vx_avec * rx + vz_avec * rz;
        const std::string cote_avec = side_from_r(R_avec);

        const long long vx_sans = sx - hx;
        const long long vz_sans = sz - hz;
        const long long dist_sans = isqrt_floor(vx_sans * vx_sans + vz_sans * vz_sans);
        const long long R_sans = vx_sans * rx + vz_sans * rz;
        const std::string cote_sans = side_from_r(R_sans);

        const long long ecart = abs_ll(dist_avec - dist_sans);
        if (ecart > ecart_max) {
            ecart_max = ecart;
        }

        std::cout << t << " AVEC " << dist_avec << " " << cote_avec
                  << " SANS " << dist_sans << " " << cote_sans << "\n";
    }

    std::cout << "ECART_MAX " << ecart_max << "\n";

    return 0;
}