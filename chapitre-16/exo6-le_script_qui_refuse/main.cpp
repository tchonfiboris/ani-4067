#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_STR = 512;
constexpr int MAX_APPAREILS = 256;

struct Appareil {
    char serie[MAX_STR];
    char etat[MAX_STR];
    char abi[MAX_STR];
};

char ascii_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}

void normaliser_chemin(const char* src, char* dst, int dst_size) {
    int len = 0;
    for (int i = 0; src[i] != '\0' && len + 1 < dst_size; ++i) {
        char c = src[i];
        if (c == '\\') {
            c = '/';
        }
        dst[len++] = ascii_lower(c);
    }
    while (len > 0 && dst[len - 1] == '/') {
        --len;
    }
    dst[len] = '\0';
}

bool commence_par_prefixe_slash(const char* chemin, const char* depot) {
    int depot_len = static_cast<int>(std::strlen(depot));
    int chemin_len = static_cast<int>(std::strlen(chemin));
    if (depot_len == 0) {
        return false;
    }
    if (chemin_len <= depot_len) {
        return false;
    }
    if (std::strncmp(chemin, depot, static_cast<size_t>(depot_len)) != 0) {
        return false;
    }
    return chemin[depot_len] == '/';
}

} // namespace

int main() {
    int S = 0;
    if (std::scanf("%d", &S) != 1) {
        return 0;
    }

    if (S == 0) {
        std::printf("AUCUN\n");
        return 0;
    }

    for (int s = 1; s <= S; ++s) {
        char config[MAX_STR];
        char depot[MAX_STR];
        char cle[MAX_STR];
        char journal[MAX_STR];
        int D = 0;

        if (std::scanf("%511s %511s %511s %511s %d", config, depot, cle, journal, &D) != 5) {
            break;
        }

        Appareil appareils[MAX_APPAREILS];
        int nb_lus = (D < MAX_APPAREILS) ? D : MAX_APPAREILS;
        for (int i = 0; i < D; ++i) {
            char serie[MAX_STR];
            char etat[MAX_STR];
            char abi[MAX_STR];
            std::scanf("%511s %511s %511s", serie, etat, abi);
            if (i < nb_lus) {
                std::strncpy(appareils[i].serie, serie, MAX_STR - 1);
                appareils[i].serie[MAX_STR - 1] = '\0';
                std::strncpy(appareils[i].etat, etat, MAX_STR - 1);
                appareils[i].etat[MAX_STR - 1] = '\0';
                std::strncpy(appareils[i].abi, abi, MAX_STR - 1);
                appareils[i].abi[MAX_STR - 1] = '\0';
            }
        }

        char mode[MAX_STR];
        std::scanf("%511s", mode);

        int codes[4] = {0, 0, 0, 0};
        bool est_pour_de_vrai = (std::strcmp(mode, "POUR_DE_VRAI") == 0);
        if (est_pour_de_vrai) {
            std::scanf("%d %d %d %d", &codes[0], &codes[1], &codes[2], &codes[3]);
        }

        // 1. Configuration
        if (std::strcmp(config, "Release") != 0) {
            std::printf("%d ARRET CONFIGURATION\n", s);
            continue;
        }
        std::printf("%d OK CONFIGURATION\n", s);

        // 2. Cle de signature
        if (std::strcmp(cle, "AUCUNE") == 0) {
            std::printf("%d ARRET CLE_ABSENTE\n", s);
            continue;
        }

        char depot_norm[MAX_STR];
        char cle_norm[MAX_STR];
        normaliser_chemin(depot, depot_norm, MAX_STR);
        normaliser_chemin(cle, cle_norm, MAX_STR);

        if (commence_par_prefixe_slash(cle_norm, depot_norm)) {
            std::printf("%d ARRET CLE_DANS_LE_DEPOT\n", s);
            continue;
        }
        std::printf("%d OK CLE\n", s);

        // 3. Journal (remarque non bloquante)
        if (std::strcmp(journal, "OUI") == 0) {
            std::printf("%d OK JOURNAL\n", s);
        } else {
            std::printf("%d REMARQUE JOURNAL\n", s);
        }

        // 4. Appareils
        int prets = 0;
        int non_autorises = 0;
        int hors_ligne = 0;
        for (int i = 0; i < nb_lus; ++i) {
            if (std::strcmp(appareils[i].etat, "device") == 0) {
                ++prets;
            } else if (std::strcmp(appareils[i].etat, "unauthorized") == 0) {
                ++non_autorises;
            } else if (std::strcmp(appareils[i].etat, "offline") == 0) {
                ++hors_ligne;
            }
        }

        if (prets > 0) {
            std::printf("%d OK APPAREILS %d\n", s, prets);
        } else if (non_autorises > 0) {
            std::printf("%d ARRET NON_AUTORISE\n", s);
            continue;
        } else if (hors_ligne > 0) {
            std::printf("%d ARRET HORS_LIGNE\n", s);
            continue;
        } else {
            std::printf("%d ARRET AUCUN_APPAREIL\n", s);
            continue;
        }

        // 5. Coherence des ABI sur les appareils prets
        const char* abi_ref = nullptr;
        bool abi_melangees = false;
        for (int i = 0; i < nb_lus; ++i) {
            if (std::strcmp(appareils[i].etat, "device") == 0) {
                if (abi_ref == nullptr) {
                    abi_ref = appareils[i].abi;
                } else if (std::strcmp(abi_ref, appareils[i].abi) != 0) {
                    abi_melangees = true;
                    break;
                }
            }
        }

        if (abi_melangees) {
            std::printf("%d ARRET ABI_MELANGEES\n", s);
            continue;
        }
        std::printf("%d OK ABI %s\n", s, abi_ref);

        // 6. Resume pre-livraison
        std::printf("%d TOUT_PASSE\n", s);

        if (!est_pour_de_vrai) {
            std::printf("%d RIEN_FAIT\n", s);
            continue;
        }

        // 7. Execution des 4 etapes
        const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
        bool echec = false;
        for (int i = 0; i < 4; ++i) {
            if (codes[i] == 0) {
                std::printf("%d FAIT %s\n", s, etapes[i]);
            } else {
                std::printf("%d ECHEC %s\n", s, etapes[i]);
                echec = true;
                break;
            }
        }

        if (!echec) {
            std::printf("%d LIVRE\n", s);
        }
    }

    return 0;
}
