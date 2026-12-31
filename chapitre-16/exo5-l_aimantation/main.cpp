#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_MURS = 4096;

struct Mur {
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

long long aimanter_coord(long long val, long long pas) {
    if (val >= 0) {
        long long q = val / pas;
        long long r = val % pas;
        if (r * 2 >= pas) {
            ++q;
        }
        return q * pas;
    } else {
        long long mag = -val;
        long long q = mag / pas;
        long long r = mag % pas;
        if (r * 2 >= pas) {
            ++q;
        }
        return -(q * pas);
    }
}

long long isqrt_u64(unsigned long long n) {
    if (n == 0) {
        return 0;
    }
    unsigned long long lo = 1;
    unsigned long long hi = 1ULL << 32;
    if (n < hi) {
        hi = n;
    }
    unsigned long long ans = 0;
    while (lo <= hi) {
        unsigned long long mid = lo + (hi - lo) / 2;
        if (mid <= n / mid) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return static_cast<long long>(ans);
}

} // namespace

int main() {
    long long pas = 0;
    int N = 0;
    if (std::scanf("%lld %d", &pas, &N) != 2) {
        return 0;
    }

    Mur murs[MAX_MURS];
    int nb_murs = (N < MAX_MURS) ? N : MAX_MURS;

    for (int i = 0; i < N; ++i) {
        char mode[32];
        long long x1 = 0, z1 = 0, x2 = 0, z2 = 0;
        if (std::scanf("%31s %lld %lld %lld %lld", mode, &x1, &z1, &x2, &z2) != 5) {
            break;
        }

        Mur m{x1, z1, x2, z2};
        if (std::strcmp(mode, "AIMANTE") == 0 && pas > 0) {
            m.x1 = aimanter_coord(x1, pas);
            m.z1 = aimanter_coord(z1, pas);
            m.x2 = aimanter_coord(x2, pas);
            m.z2 = aimanter_coord(z2, pas);
        }

        if (i < nb_murs) {
            murs[i] = m;
        }
    }

    for (int i = 0; i < nb_murs; ++i) {
        std::printf("%d %lld %lld %lld %lld\n", i + 1, murs[i].x1, murs[i].z1, murs[i].x2, murs[i].z2);
    }

    int joints_ok = 0;
    long long fente_max = 0;

    for (int i = 0; i < nb_murs; ++i) {
        int suivant = (i + 1) % nb_murs;
        long long ex = murs[suivant].x1 - murs[i].x2;
        long long ez = murs[suivant].z1 - murs[i].z2;

        if (ex == 0 && ez == 0) {
            ++joints_ok;
        } else {
            unsigned long long ux = static_cast<unsigned long long>(ex < 0 ? -ex : ex);
            unsigned long long uz = static_cast<unsigned long long>(ez < 0 ? -ez : ez);
            unsigned long long dist2 = ux * ux + uz * uz;
            long long fente = isqrt_u64(dist2);
            if (fente > fente_max) {
                fente_max = fente;
            }
        }
    }

    std::printf("JOINTS %d SUR %d\n", joints_ok, N);
    std::printf("FENTE_MAX %lld\n", fente_max);

    return 0;
}
