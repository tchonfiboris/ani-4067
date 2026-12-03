#include <iostream>
#include <vector>

struct Vue {
    long long cx;
    long long cz;
    int k;
};

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

// Transforme un point du monde dans le repère de la caméra
void transformer_point(long long wx, long long wz, const Vue& vue, long long& rx, long long& rz) {
    long long dx = wx - vue.cx;
    long long dz = wz - vue.cz;

    if (vue.k == 0) {
        rx = dx;
        rz = dz;
    } else if (vue.k == 1) {
        rx = dz;
        rz = -dx;
    } else if (vue.k == 2) {
        rx = -dx;
        rz = -dz;
    } else { // vue.k == 3
        rx = -dz;
        rz = dx;
    }
}

// Vérifie si la boîte englobante [min_x, max_x] x [min_z, max_z] est éliminée
bool est_elimine(long long min_x, long long max_x, long long min_z, long long max_z, const Vue& vue, long long f) {
    long long coins_x[4] = {min_x, min_x, max_x, max_x};
    long long coins_z[4] = {min_z, max_z, min_z, max_z};

    int dehors_droite = 0;
    int dehors_gauche = 0;
    int dehors_fond = 0;

    for (int i = 0; i < 4; ++i) {
        long long rx, rz;
        transformer_point(coins_x[i], coins_z[i], vue, rx, rz);

        if (rx + rz > 0) {
            ++dehors_droite;
        }
        if (rz - rx > 0) {
            ++dehors_gauche;
        }
        if (rz < -f) {
            ++dehors_fond;
        }
    }

    return (dehors_droite == 4) || (dehors_gauche == 4) || (dehors_fond == 4);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long f;
    int v;
    if (!(std::cin >> f >> v)) {
        return 0;
    }

    if (v == 0) {
        std::cout << "AUCUNE VUE" << std::endl;
        return 0;
    }

    std::vector<Vue> vues(v);
    for (int j = 0; j < v; ++j) {
        std::cin >> vues[j].cx >> vues[j].cz >> vues[j].k;
    }

    int n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Objet> objets(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> objets[i].x >> objets[i].z >> objets[i].hx >> objets[i].hz;
    }

    for (int j = 0; j < v; ++j) {
        int juste_elimines = 0;
        int juste_dessines = 0;
        int oubli_elimines = 0;
        int oubli_dessines = 0;

        for (int i = 0; i < n; ++i) {
            // Boîte juste : centrée en (x, z)
            if (est_elimine(objets[i].x - objets[i].hx, objets[i].x + objets[i].hx,
                            objets[i].z - objets[i].hz, objets[i].z + objets[i].hz,
                            vues[j], f)) {
                ++juste_elimines;
            } else {
                ++juste_dessines;
            }

            // Boîte oubliée : laissée à l'origine (0, 0)
            if (est_elimine(-objets[i].hx, objets[i].hx,
                            -objets[i].hz, objets[i].hz,
                            vues[j], f)) {
                ++oubli_elimines;
            } else {
                ++oubli_dessines;
            }
        }

        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << juste_elimines
                  << " DESSINES " << juste_dessines << std::endl;
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << oubli_elimines
                  << " DESSINES " << oubli_dessines << std::endl;
    }

    return 0;
}