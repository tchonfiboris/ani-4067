#include <cstdio>
#include <cstring>

namespace {

constexpr int MAX_MURS = 4096;
constexpr int MAX_PILE = 4096;

struct Mur {
    int id;
    double x1;
    double z1;
    double x2;
    double z2;
    bool actif;
};

int trouver_index_mur(const Mur murs[MAX_MURS], int nb_murs, int id) {
    for (int i = 0; i < nb_murs; ++i) {
        if (murs[i].id == id) {
            return i;
        }
    }
    return -1;
}

void trier_murs_par_id(Mur* ordre[MAX_MURS], int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (ordre[j]->id < ordre[i]->id) {
                Mur* tmp = ordre[i];
                ordre[i] = ordre[j];
                ordre[j] = tmp;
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

    Mur murs[MAX_MURS];
    int nb_murs = 0;

    int pile_faites[MAX_PILE];
    int nb_faites = 0;

    int pile_defaites[MAX_PILE];
    int nb_defaites = 0;

    int prochain_id = 1;
    int bouton_avant = 0;

    double coin_x = 0.0;
    double coin_z = 0.0;
    double courant_x = 0.0;
    double courant_z = 0.0;

    for (int t = 1; t <= N; ++t) {
        char token[32];
        if (std::scanf("%31s", token) != 1) {
            break;
        }

        const char* phase = "VISEE";

        if (std::strcmp(token, "ANNULER") == 0) {
            if (nb_faites == 0) {
                phase = "REFUSE";
            } else {
                int id = pile_faites[--nb_faites];
                int idx = trouver_index_mur(murs, nb_murs, id);
                if (idx >= 0) {
                    murs[idx].actif = false;
                }
                pile_defaites[nb_defaites++] = id;
                phase = "ANNULE";
            }
        } else if (std::strcmp(token, "REFAIRE") == 0) {
            if (nb_defaites == 0) {
                phase = "REFUSE";
            } else {
                int id = pile_defaites[--nb_defaites];
                int idx = trouver_index_mur(murs, nb_murs, id);
                if (idx >= 0) {
                    murs[idx].actif = true;
                }
                pile_faites[nb_faites++] = id;
                phase = "REFAIT";
            }
        } else {
            int b = 0;
            double x = 0.0;
            double z = 0.0;
            std::sscanf(token, "%d", &b);
            std::scanf("%lf %lf", &x, &z);

            if (b == 1 && bouton_avant == 0) {
                coin_x = x;
                coin_z = z;
                courant_x = x;
                courant_z = z;
                phase = "DEBUT";
            } else if (b == 1 && bouton_avant == 1) {
                courant_x = x;
                courant_z = z;
                phase = "APERCU";
            } else if (b == 0 && bouton_avant == 1) {
                double dx = courant_x - coin_x;
                double dz = courant_z - coin_z;
                if (dx * dx + dz * dz < 100.0) {
                    phase = "TROP_COURT";
                } else if (nb_murs < MAX_MURS && nb_faites < MAX_PILE) {
                    int id = prochain_id++;
                    murs[nb_murs++] = Mur{id, coin_x, coin_z, courant_x, courant_z, true};
                    pile_faites[nb_faites++] = id;
                    nb_defaites = 0;
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }

            bouton_avant = b;
        }

        int e = 0;
        for (int i = 0; i < nb_murs; ++i) {
            if (murs[i].actif) {
                ++e;
            }
        }

        std::printf("%d %s %d %d %d\n", t, phase, e, nb_faites, nb_defaites);
    }

    Mur* actifs[MAX_MURS];
    int nb_actifs = 0;
    for (int i = 0; i < nb_murs; ++i) {
        if (murs[i].actif) {
            actifs[nb_actifs++] = &murs[i];
        }
    }

    if (nb_actifs == 0) {
        std::printf("AUCUN\n");
    } else {
        trier_murs_par_id(actifs, nb_actifs);
        for (int i = 0; i < nb_actifs; ++i) {
            std::printf(
                "MUR %d %.10g %.10g %.10g %.10g\n",
                actifs[i]->id,
                actifs[i]->x1,
                actifs[i]->z1,
                actifs[i]->x2,
                actifs[i]->z2
            );
        }
    }

    return 0;
}
