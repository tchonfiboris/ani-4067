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

std::pair<long long, long long> rotate_quarter_turns(long long a, long long b, int k) {
    switch (k) {
        case 0:
            return {a, b};
        case 1:
            return {b, -a};
        case 2:
            return {-a, -b};
        case 3:
        default:
            return {-b, a};
    }
}

std::pair<long long, long long> head_forward(int hk) {
    switch (hk) {
        case 0:
            return {0, -1};
        case 1:
            return {-1, 0};
        case 2:
            return {0, 1};
        case 3:
        default:
            return {1, 0};
    }
}

std::pair<long long, long long> head_right(int hk) {
    switch (hk) {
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

long long abs_ll(long long v) {
    return (v < 0) ? -v : v;
}

std::string eval_visibility(long long px, long long pz,
                            long long hx, long long hz,
                            int hk, long long& vu_counter) {
    const long long vx = px - hx;
    const long long vz = pz - hz;

    const auto [fwd_x, fwd_z] = head_forward(hk);
    const auto [right_x, right_z] = head_right(hk);

    const long long F = vx * fwd_x + vz * fwd_z;
    const long long G = vx * right_x + vz * right_z;

    if (F > 0 && abs_ll(G) <= F) {
        ++vu_counter;
        return "VU";
    }
    return "HORS";
}

} // namespace

int main() {
    long long mx, mz, bx, bz, tx, tz, ax, az;
    if (!(std::cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    long long vu_monde = 0;
    long long vu_corps = 0;
    long long vu_main = 0;
    long long vu_tete = 0;

    for (int t = 1; t <= N; ++t) {
        long long hx, hz, hk_raw, px, pz, pk_raw;
        std::cin >> hx >> hz >> hk_raw >> px >> pz >> pk_raw;

        const int hk = mod4(hk_raw);
        const int pk = mod4(pk_raw);

        // MONDE
        const long long monde_x = mx;
        const long long monde_z = mz;
        const std::string etat_monde = eval_visibility(monde_x, monde_z, hx, hz, hk, vu_monde);

        // CORPS : suit la position de la tête, jamais son lacet
        const long long corps_x = hx + bx;
        const long long corps_z = hz + bz;
        const std::string etat_corps = eval_visibility(corps_x, corps_z, hx, hz, hk, vu_corps);

        // MAIN : position de la main + (ax, az) tourné du lacet de la main
        const auto [rax, raz] = rotate_quarter_turns(ax, az, pk);
        const long long main_x = px + rax;
        const long long main_z = pz + raz;
        const std::string etat_main = eval_visibility(main_x, main_z, hx, hz, hk, vu_main);

        // TETE : position de la tête + (tx, tz) tourné du lacet de la tête
        const auto [rtx, rtz] = rotate_quarter_turns(tx, tz, hk);
        const long long tete_x = hx + rtx;
        const long long tete_z = hz + rtz;
        const std::string etat_tete = eval_visibility(tete_x, tete_z, hx, hz, hk, vu_tete);

        std::cout << t << " MONDE " << monde_x << " " << monde_z << " " << etat_monde << "\n";
        std::cout << t << " CORPS " << corps_x << " " << corps_z << " " << etat_corps << "\n";
        std::cout << t << " MAIN " << main_x << " " << main_z << " " << etat_main << "\n";
        std::cout << t << " TETE " << tete_x << " " << tete_z << " " << etat_tete << "\n";
    }

    std::cout << "VU MONDE " << vu_monde
              << " CORPS " << vu_corps
              << " MAIN " << vu_main
              << " TETE " << vu_tete << "\n";

    return 0;
}