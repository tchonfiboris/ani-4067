#include <cmath>
#include <iostream>

int main() {
    long long cx, cy, zp, W, H;
    if (!(std::cin >> cx >> cy >> zp >> W >> H)) {
        return 0;
    }

    long long PX, PY;
    if (!(std::cin >> PX >> PY)) {
        return 0;
    }

    int R;
    if (!(std::cin >> R)) {
        return 0;
    }

    if (R == 0) {
        std::cout << "TOUCHES 0 SUR 0\n";
        return 0;
    }

    const double cx_d = static_cast<double>(cx);
    const double cy_d = static_cast<double>(cy);
    const double zp_d = static_cast<double>(zp);
    const double W_d = static_cast<double>(W);
    const double H_d = static_cast<double>(H);
    const double PX_d = static_cast<double>(PX);
    const double PY_d = static_cast<double>(PY);

    const double left_x = cx_d - 0.5 * W_d;
    const double top_y = cy_d + 0.5 * H_d;

    long long touches = 0;

    for (int i = 1; i <= R; ++i) {
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // 1, 2, 3. Trois refus testés dans l'ordre avant tout calcul d'intersection
        if (oz <= zp) {
            std::cout << i << " DOS\n";
            continue;
        }
        if (dz == 0) {
            std::cout << i << " PARALLELE\n";
            continue;
        }
        if (dz > 0) {
            std::cout << i << " OPPOSE\n";
            continue;
        }

        // 4. Intersection avec le plan z = zp en virgule flottante
        const double ox_d = static_cast<double>(ox);
        const double oy_d = static_cast<double>(oy);
        const double oz_d = static_cast<double>(oz);
        const double dx_d = static_cast<double>(dx);
        const double dy_d = static_cast<double>(dy);
        const double dz_d = static_cast<double>(dz);

        const double t = (zp_d - oz_d) / dz_d;
        const double x = ox_d + t * dx_d;
        const double y = oy_d + t * dy_d;

        // 5. Coordonnées normalisées (u de gauche à droite, v du haut vers le bas)
        const double u = (x - left_x) / W_d;
        const double v = (top_y - y) / H_d;

        // 6. Hors du rectangle [0, 1[ x [0, 1[
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::cout << i << " HORS\n";
            continue;
        }

        // 7. Conversion en indices de pixels (colonne, ligne)
        const long long col = static_cast<long long>(std::floor(u * PX_d));
        const long long lig = static_cast<long long>(std::floor(v * PY_d));

        ++touches;
        std::cout << i << " PIXEL " << col << " " << lig << "\n";
    }

    std::cout << "TOUCHES " << touches << " SUR " << R << "\n";

    return 0;
}