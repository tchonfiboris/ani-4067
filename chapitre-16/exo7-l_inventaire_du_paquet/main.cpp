#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_CHEMIN = 512;
constexpr int MAX_TYPE = 64;
constexpr int MAX_SORTIES = 8192;
constexpr std::uint64_t SEUIL_OCTETS = 102400ULL;

struct LigneSortie {
    char chemin[MAX_CHEMIN];
    std::uint64_t octets;
    char verdict[MAX_TYPE];
    bool a_ratio;
    std::uint64_t ratio;
};

} // namespace

int main() {
    int N = 0;
    if (std::scanf("%d", &N) != 1) {
        return 0;
    }

    if (N == 0) {
        std::printf("AUCUN\n");
        std::printf("TOTAL 0\n");
        std::printf("GAIN 0\n");
        std::printf("APRES 0\n");
        return 0;
    }

    LigneSortie sorties[MAX_SORTIES];
    int nb_sorties = 0;

    std::uint64_t total = 0;
    std::uint64_t gain = 0;

    for (int i = 0; i < N; ++i) {
        char chemin[MAX_CHEMIN];
        std::uint64_t octets = 0;
        char type[MAX_TYPE];

        if (std::scanf("%511s %llu %63s", chemin, &octets, type) != 3) {
            break;
        }

        total += octets;

        const char* verdict = "A_JUSTIFIER";
        bool a_ratio = false;
        std::uint64_t ratio = 1;

        if (std::strcmp(type, "TEXTURE") == 0) {
            std::uint64_t livree = 0;
            std::uint64_t employee = 0;
            std::scanf("%llu %llu", &livree, &employee);

            if (employee > 0 && livree > employee) {
                std::uint64_t q = livree / employee;
                ratio = q * q;
                verdict = "REDUIRE";
                a_ratio = true;
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (std::strcmp(type, "EXECUTABLE") == 0) {
            char config[MAX_TYPE];
            std::scanf("%63s", config);

            if (std::strcmp(config, "Release") == 0) {
                verdict = "NECESSAIRE";
            } else {
                verdict = "REFAIRE_EN_RELEASE";
            }
        }

        if (octets > SEUIL_OCTETS) {
            if (a_ratio && ratio > 0) {
                gain += octets - (octets / ratio);
            }

            if (nb_sorties < MAX_SORTIES) {
                LigneSortie& s = sorties[nb_sorties++];
                std::strncpy(s.chemin, chemin, MAX_CHEMIN - 1);
                s.chemin[MAX_CHEMIN - 1] = '\0';
                s.octets = octets;
                std::strncpy(s.verdict, verdict, MAX_TYPE - 1);
                s.verdict[MAX_TYPE - 1] = '\0';
                s.a_ratio = a_ratio;
                s.ratio = ratio;
            }
        }
    }

    if (nb_sorties == 0) {
        std::printf("AUCUN\n");
    } else {
        for (int i = 0; i < nb_sorties; ++i) {
            if (sorties[i].a_ratio) {
                std::printf(
                    "%s %llu %s %llu\n",
                    sorties[i].chemin,
                    sorties[i].octets,
                    sorties[i].verdict,
                    sorties[i].ratio
                );
            } else {
                std::printf(
                    "%s %llu %s\n",
                    sorties[i].chemin,
                    sorties[i].octets,
                    sorties[i].verdict
                );
            }
        }
    }

    std::uint64_t apres = total - gain;
    std::printf("TOTAL %llu\n", total);
    std::printf("GAIN %llu\n", gain);
    std::printf("APRES %llu\n", apres);

    return 0;
}
