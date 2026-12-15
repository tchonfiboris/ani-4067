#include <iostream>

int main() {
    long long L;
    if (!(std::cin >> L)) {
        return 0;
    }

    long long px, pz;
    if (!(std::cin >> px >> pz)) {
        return 0;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    bool prev_held = false;
    bool last_aim_valid = false;
    long long last_aim_x = 0;
    long long last_aim_z = 0;
    long long jumps_count = 0;

    for (int i = 1; i <= N; ++i) {
        long long g, ox, oy, oz, dx, dy, dz;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        const bool held = (g != 0);

        if (held) {
            if (dy >= 0) {
                last_aim_valid = false;
                std::cout << i << " VISE HORS\n";
            } else {
                const long long denom = -dy; // strictement positif car dy < 0
                const long long hit_x = ox + (dx * oy) / denom;
                const long long hit_z = oz + (dz * oy) / denom;

                if (hit_x >= -L && hit_x <= L && hit_z >= -L && hit_z <= L) {
                    last_aim_valid = true;
                    last_aim_x = hit_x;
                    last_aim_z = hit_z;
                    std::cout << i << " VISE " << hit_x << " " << hit_z << "\n";
                } else {
                    last_aim_valid = false;
                    std::cout << i << " VISE HORS\n";
                }
            }
        } else if (prev_held) {
            // Relâchement de la gâchette : on s'appuie uniquement sur la dernière image tenue
            if (last_aim_valid) {
                px = last_aim_x;
                pz = last_aim_z;
                ++jumps_count;
                std::cout << i << " SAUT " << px << " " << pz << "\n";
            } else {
                std::cout << i << " ANNULE\n";
            }
        }

        prev_held = held;
    }

    std::cout << "POSITION " << px << " " << pz << "\n";
    std::cout << "SAUTS " << jumps_count << "\n";

    return 0;
}