#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_LIGNE = 4096;
constexpr int MAX_CHAMPS = 64;
constexpr int MAX_CHAMP_LEN = 256;
constexpr int MAX_APPAREILS = 2048;

struct Appareil {
    char serie[MAX_CHAMP_LEN];
    char etat[MAX_CHAMP_LEN];
    char abi[MAX_CHAMP_LEN];
};

bool est_chiffre(char c) {
    return c >= '0' && c <= '9';
}

bool est_lettre(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool est_car_serie_base(char c) {
    return est_lettre(c) || est_chiffre(c) || c == '.' || c == '_' || c == '-';
}

void retirer_couleurs(const char* src, char* dst, int dst_size) {
    int i = 0;
    int out = 0;

    while (src[i] != '\0' && out + 1 < dst_size) {
        if (src[i] == '^' && src[i + 1] == '[' && src[i + 2] == '[') {
            int j = i + 3;
            bool ok = false;
            while (src[j] != '\0') {
                if (src[j] == 'm') {
                    ok = true;
                    i = j + 1;
                    break;
                }
                if (!est_chiffre(src[j]) && src[j] != ';') {
                    break;
                }
                ++j;
            }
            if (ok) {
                continue;
            }
        }
        dst[out++] = src[i++];
    }
    dst[out] = '\0';
}

int decouper_champs(const char* ligne, char champs[][MAX_CHAMP_LEN], int max_champs) {
    int count = 0;
    int i = 0;

    while (ligne[i] != '\0' && count < max_champs) {
        while (ligne[i] == ' ' || ligne[i] == '\t' || ligne[i] == '\r' || ligne[i] == '\n') {
            ++i;
        }
        if (ligne[i] == '\0') {
            break;
        }

        int len = 0;
        while (ligne[i] != '\0' && ligne[i] != ' ' && ligne[i] != '\t' &&
               ligne[i] != '\r' && ligne[i] != '\n') {
            if (len + 1 < MAX_CHAMP_LEN) {
                champs[count][len++] = ligne[i];
            }
            ++i;
        }
        champs[count][len] = '\0';
        ++count;
    }

    return count;
}

bool est_numero_serie_valide(const char* s) {
    if (s[0] == '\0') {
        return false;
    }

    int i = 0;
    bool a_alnum = false;
    bool a_base = false;

    while (s[i] != '\0' && s[i] != ':') {
        if (!est_car_serie_base(s[i])) {
            return false;
        }
        if (est_lettre(s[i]) || est_chiffre(s[i])) {
            a_alnum = true;
        }
        a_base = true;
        ++i;
    }

    if (!a_base || !a_alnum) {
        return false;
    }

    if (s[i] == ':') {
        ++i;
        if (s[i] == '\0') {
            return false;
        }
        while (s[i] != '\0') {
            if (!est_chiffre(s[i])) {
                return false;
            }
            ++i;
        }
    }

    return true;
}

void copier_chaine(char* dst, const char* src, int dst_size) {
    std::strncpy(dst, src, static_cast<size_t>(dst_size - 1));
    dst[dst_size - 1] = '\0';
}

} // namespace

int main() {
    Appareil appareils[MAX_APPAREILS];
    int nb_appareils = 0;
    int nb_prets = 0;
    bool a_unauthorized = false;
    bool a_offline = false;
    bool vu_serial = false;

    char brute[MAX_LIGNE];
    char propre[MAX_LIGNE];
    char champs[MAX_CHAMPS][MAX_CHAMP_LEN];

    while (std::fgets(brute, MAX_LIGNE, std::stdin) != nullptr) {
        retirer_couleurs(brute, propre, MAX_LIGNE);
        int nb_champs = decouper_champs(propre, champs, MAX_CHAMPS);
        if (nb_champs == 0) {
            continue;
        }

        if (!vu_serial) {
            if (std::strcmp(champs[0], "SERIAL") == 0) {
                vu_serial = true;
            }
            continue;
        }

        if (nb_champs >= 4 && est_numero_serie_valide(champs[0])) {
            const char* serie = champs[0];
            const char* etat = champs[1];
            const char* abi = champs[nb_champs - 1];

            if (nb_appareils < MAX_APPAREILS) {
                copier_chaine(appareils[nb_appareils].serie, serie, MAX_CHAMP_LEN);
                copier_chaine(appareils[nb_appareils].etat, etat, MAX_CHAMP_LEN);
                copier_chaine(appareils[nb_appareils].abi, abi, MAX_CHAMP_LEN);
                ++nb_appareils;
            }

            if (std::strcmp(etat, "device") == 0) {
                ++nb_prets;
            } else if (std::strcmp(etat, "unauthorized") == 0) {
                a_unauthorized = true;
            } else if (std::strcmp(etat, "offline") == 0) {
                a_offline = true;
            }
        }
    }

    for (int i = 0; i < nb_appareils; ++i) {
        std::printf("%d %s %s\n", i + 1, appareils[i].serie, appareils[i].etat);
    }

    std::printf("APPAREILS %d PRETS %d\n", nb_appareils, nb_prets);

    if (nb_prets == 0) {
        if (a_unauthorized) {
            std::printf("NON_AUTORISE\n");
        } else if (a_offline) {
            std::printf("HORS_LIGNE\n");
        } else {
            std::printf("AUCUN\n");
        }
        return 0;
    }

    const char* abi_ref = nullptr;
    const char* serie_cible = nullptr;
    bool abi_melangees = false;

    for (int i = 0; i < nb_appareils; ++i) {
        if (std::strcmp(appareils[i].etat, "device") == 0) {
            if (abi_ref == nullptr) {
                abi_ref = appareils[i].abi;
                serie_cible = appareils[i].serie;
            } else if (std::strcmp(abi_ref, appareils[i].abi) != 0) {
                abi_melangees = true;
                break;
            }
        }
    }

    if (abi_melangees) {
        std::printf("ABI_MELANGEES\n");
    } else {
        std::printf("CIBLE %s %s\n", serie_cible, abi_ref);
    }

    return 0;
}
