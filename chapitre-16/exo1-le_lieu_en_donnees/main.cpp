#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_ELEM = 4096;
constexpr int MAX_GARDES = 4096;
constexpr int MAX_NOM = 128;

struct Element {
    bool actif;
    uint32_t id;
    char nom[MAX_NOM];
};

struct Garde {
    char nom[MAX_NOM];
    uint32_t id_stable;
    uint32_t id_reutilise;
};

struct Lieu {
    Element elements[MAX_ELEM];
    int count;
    uint32_t prochain_id;
};

int trouver_par_nom(const Lieu& lieu, const char* nom) {
    for (int i = 0; i < lieu.count; ++i) {
        if (lieu.elements[i].actif && std::strcmp(lieu.elements[i].nom, nom) == 0) {
            return i;
        }
    }
    return -1;
}

const char* trouver_nom_par_id(const Lieu& lieu, uint32_t id) {
    for (int i = 0; i < lieu.count; ++i) {
        if (lieu.elements[i].actif && lieu.elements[i].id == id) {
            return lieu.elements[i].nom;
        }
    }
    return nullptr;
}

bool id_occupe(const Lieu& lieu, uint32_t id) {
    return trouver_nom_par_id(lieu, id) != nullptr;
}

uint32_t plus_petit_id_libre(const Lieu& lieu) {
    uint32_t candidat = 1;
    while (id_occupe(lieu, candidat)) {
        ++candidat;
    }
    return candidat;
}

void ajouter_element(Lieu& lieu, uint32_t id, const char* nom) {
    if (lieu.count >= MAX_ELEM) {
        return;
    }
    Element& e = lieu.elements[lieu.count++];
    e.actif = true;
    e.id = id;
    std::strncpy(e.nom, nom, MAX_NOM - 1);
    e.nom[MAX_NOM - 1] = '\0';
}

void supprimer_element(Lieu& lieu, const char* nom) {
    int idx = trouver_par_nom(lieu, nom);
    if (idx >= 0) {
        lieu.elements[idx].actif = false;
    }
}

void trier_par_id_croissant(Lieu& lieu) {
    for (int i = 0; i < lieu.count; ++i) {
        for (int j = i + 1; j < lieu.count; ++j) {
            if (lieu.elements[j].id < lieu.elements[i].id) {
                Element tmp = lieu.elements[i];
                lieu.elements[i] = lieu.elements[j];
                lieu.elements[j] = tmp;
            }
        }
    }
}

} // namespace

int main() {
    int N = 0;
    if (std::scanf("%d", &N) != 1) {
        return 0;
    }

    Lieu stable{};
    stable.count = 0;
    stable.prochain_id = 1;

    Lieu reutilise{};
    reutilise.count = 0;
    reutilise.prochain_id = 1;

    Garde gardes[MAX_GARDES];
    int nb_gardes = 0;

    int erreurs = 0;

    for (int op = 0; op < N; ++op) {
        char cmd[32];
        if (std::scanf("%31s", cmd) != 1) {
            break;
        }

        if (std::strcmp(cmd, "AJOUT") == 0) {
            char nom[MAX_NOM];
            std::scanf("%127s", nom);

            uint32_t id_s = stable.prochain_id++;
            ajouter_element(stable, id_s, nom);

            uint32_t id_r = plus_petit_id_libre(reutilise);
            ajouter_element(reutilise, id_r, nom);
        } else if (std::strcmp(cmd, "SUPPR") == 0) {
            char nom[MAX_NOM];
            std::scanf("%127s", nom);

            supprimer_element(stable, nom);
            supprimer_element(reutilise, nom);
        } else if (std::strcmp(cmd, "GARDE") == 0) {
            char nom[MAX_NOM];
            std::scanf("%127s", nom);

            int idx_s = trouver_par_nom(stable, nom);
            int idx_r = trouver_par_nom(reutilise, nom);
            if (idx_s >= 0 && idx_r >= 0 && nb_gardes < MAX_GARDES) {
                Garde& g = gardes[nb_gardes++];
                std::strncpy(g.nom, nom, MAX_NOM - 1);
                g.nom[MAX_NOM - 1] = '\0';
                g.id_stable = stable.elements[idx_s].id;
                g.id_reutilise = reutilise.elements[idx_r].id;
            }
        } else if (std::strcmp(cmd, "RETROUVE") == 0) {
            int g_idx = 0;
            std::scanf("%d", &g_idx);

            const Garde& g = gardes[g_idx - 1];
            const char* nom_s = trouver_nom_par_id(stable, g.id_stable);
            const char* nom_r = trouver_nom_par_id(reutilise, g.id_reutilise);

            const char* out_s = nom_s ? nom_s : "ABSENT";
            const char* out_r = nom_r ? nom_r : "ABSENT";

            std::printf("%d STABLE %s REUTILISE %s\n", g_idx, out_s, out_r);

            if (nom_r != nullptr && std::strcmp(nom_r, g.nom) != 0) {
                ++erreurs;
            }
        }
    }

    trier_par_id_croissant(stable);

    bool au_moins_un = false;
    for (int i = 0; i < stable.count; ++i) {
        if (stable.elements[i].actif) {
            std::printf("%u %s\n", stable.elements[i].id, stable.elements[i].nom);
            au_moins_un = true;
        }
    }
    if (!au_moins_un) {
        std::printf("AUCUN\n");
    }

    std::printf("PROCHAIN %u\n", stable.prochain_id);
    std::printf("ERREURS %d\n", erreurs);

    return 0;
}
