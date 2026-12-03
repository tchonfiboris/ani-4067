#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string mode;
    long long in_w, in_h;
    if (!(std::cin >> mode >> in_w >> in_h)) {
        return 0;
    }

    long long rec_w = (mode == "SIM") ? (in_w / 2) : in_w;
    long long rec_h = in_h;

    long long a, b, t;
    if (!(std::cin >> a >> b >> t)) {
        return 0;
    }

    long long n;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::cout << "RECOMMANDE " << rec_w << " " << rec_h << std::endl;

    long long meilleure = -1;

    for (long long i = 0; i < n; ++i) {
        long long s;
        std::cin >> s;

        if (s < 20) {
            s = 20;
        } else if (s > 200) {
            s = 200;
        }

        long long w = (rec_w * s) / 100;
        long long h = (rec_h * s) / 100;

        if (w < 64) {
            w = 64;
        }
        if (h < 64) {
            h = 64;
        }

        long long p = w * h;
        long long gpu = a + (b * p) / 1000000;

        if (gpu <= t) {
            std::cout << s << " " << w << " " << h << " " << p << " " << gpu << " OK" << std::endl;
            if (s > meilleure) {
                meilleure = s;
            }
        } else {
            std::cout << s << " " << w << " " << h << " " << p << " " << gpu << " TROP" << std::endl;
        }
    }

    if (meilleure == -1) {
        std::cout << "MEILLEURE AUCUNE" << std::endl;
    } else {
        std::cout << "MEILLEURE " << meilleure << std::endl;
    }

    return 0;
}