#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    char type;
    long long x, y, z;
};

int main() {
    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    long long ox = 0;
    long long oz = 0;
    for (int i = 0; i < N; ++i) {
        long long dx, dz;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx, ty, tz;
    std::cin >> tx >> ty >> tz;

    int M;
    std::cin >> M;

    std::vector<Objet> objets;
    objets.reserve(M > 0 ? static_cast<size_t>(M) : 0);
    for (int i = 0; i < M; ++i) {
        Objet obj;
        std::cin >> obj.nom >> obj.type >> obj.x >> obj.y >> obj.z;
        objets.push_back(obj);
    }

    std::cout << "DECALAGE " << ox << " " << oz << "\n";

    if (M == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    // Position de la caméra dans les deux versions
    const long long cam_x = tx + ox;
    const long long cam_y = ty;
    const long long cam_z = tz + oz;

    std::vector<std::string> decroches;

    for (const auto& obj : objets) {
        // Version JUSTE : un objet S suit le décalage (ox, oz) ; un objet D reste fixe
        const long long juste_world_x = (obj.type == 'S') ? (obj.x + ox) : obj.x;
        const long long juste_world_y = obj.y;
        const long long juste_world_z = (obj.type == 'S') ? (obj.z + oz) : obj.z;

        const long long jx = juste_world_x - cam_x;
        const long long jy = juste_world_y - cam_y;
        const long long jz = juste_world_z - cam_z;

        // Version MOITIE : seule la caméra est décalée ; l'objet reste en (x, y, z)
        const long long mx = obj.x - cam_x;
        const long long my = obj.y - cam_y;
        const long long mz = obj.z - cam_z;

        std::cout << obj.nom
                  << " JUSTE " << jx << " " << jy << " " << jz
                  << " MOITIE " << mx << " " << my << " " << mz << "\n";

        if (jx != mx || jy != my || jz != mz) {
            decroches.push_back(obj.nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const auto& nom : decroches) {
            std::cout << " " << nom;
        }
    }
    std::cout << "\n";

    return 0;
}