#include <iostream>
#include <string>

int main() {
    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    if (N == 0) {
        std::cout << "INCOMPLETS 0 SUR 0\n";
        return 0;
    }

    long long incomplets = 0;

    for (int i = 1; i <= N; ++i) {
        long long fx, fy, fz;
        long long ux, uy, uz;
        long long sx, sy, sz;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;

        // 2. Produit vectoriel r = f x u (avant puis haut)
        const long long rx = fy * uz - fz * uy;
        const long long ry = fz * ux - fx * uz;
        const long long rz = fx * uy - fy * ux;

        const bool r_nul = (rx == 0 && ry == 0 && rz == 0);
        const bool u_nul = (ux == 0 && uy == 0 && uz == 0);

        if (r_nul || u_nul) {
            ++incomplets;
        }

        // 3. COTE
        std::string cote;
        if (r_nul) {
            cote = "SANS_DROITE";
        } else {
            const long long R = sx * rx + sy * ry + sz * rz;
            if (R > 0) {
                cote = "DROITE";
            } else if (R < 0) {
                cote = "GAUCHE";
            } else {
                cote = "MILIEU";
            }
        }

        // 4. HAUT
        std::string haut;
        if (u_nul) {
            haut = "INCONNU";
        } else {
            const long long U = sx * ux + sy * uy + sz * uz;
            if (U > 0) {
                haut = "DESSUS";
            } else if (U < 0) {
                haut = "DESSOUS";
            } else {
                haut = "NIVEAU";
            }
        }

        // 5. AVANT
        const long long F = sx * fx + sy * fy + sz * fz;
        std::string avant;
        if (F > 0) {
            avant = "DEVANT";
        } else if (F < 0) {
            avant = "DERRIERE";
        } else {
            avant = "TRAVERS";
        }

        std::cout << i << " " << cote << " " << haut << " " << avant << "\n";
    }

    std::cout << "INCOMPLETS " << incomplets << " SUR " << N << "\n";

    return 0;
}