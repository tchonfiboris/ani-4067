#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Config {
    std::string modele;
    long long min_dist;
    long long max_dist;
    long long r;
};

double clamp01(double x) {
    if (x < 0.0) {
        return 0.0;
    }
    if (x > 1.0) {
        return 1.0;
    }
    return x;
}

double compute_raw_gain(const Config& cfg, long long dist) {
    const double d = static_cast<double>(dist);
    const double min_d = static_cast<double>(cfg.min_dist);
    const double max_d = static_cast<double>(cfg.max_dist);
    const double c = static_cast<double>(cfg.r) / 100.0;

    if (cfg.modele == "AUCUN") {
        return 1.0;
    }

    if (cfg.modele == "INVERSE") {
        if (dist < cfg.min_dist) {
            return 1.0;
        }
        if (dist > cfg.max_dist) {
            return 0.0;
        }
        return min_d / (min_d + c * (d - min_d));
    }

    if (cfg.modele == "LINEAIRE") {
        const double raw = 1.0 - (c * (d - min_d)) / (max_d - min_d);
        return clamp01(raw);
    }

    if (cfg.modele == "EXPONENTIEL") {
        if (dist < cfg.min_dist) {
            return 1.0;
        }
        const double raw = std::pow(d / min_d, -c);
        return clamp01(raw);
    }

    return 1.0;
}

} // namespace

int main() {
    int K;
    if (!(std::cin >> K)) {
        return 0;
    }

    std::vector<Config> configs(static_cast<size_t>(K));
    for (int i = 0; i < K; ++i) {
        std::cin >> configs[static_cast<size_t>(i)].modele
                 >> configs[static_cast<size_t>(i)].min_dist
                 >> configs[static_cast<size_t>(i)].max_dist
                 >> configs[static_cast<size_t>(i)].r;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    std::vector<long long> distances(static_cast<size_t>(N));
    for (int j = 0; j < N; ++j) {
        std::cin >> distances[static_cast<size_t>(j)];
    }

    for (int i = 0; i < K; ++i) {
        const int cfg_index = i + 1;
        const Config& cfg = configs[static_cast<size_t>(i)];

        if (N == 0) {
            std::cout << cfg_index << " ECART 0.000\n";
            continue;
        }

        long long min_milli = 0;
        long long max_milli = 0;
        bool first = true;

        for (int j = 0; j < N; ++j) {
            const long long dist = distances[static_cast<size_t>(j)];
            const double raw_gain = compute_raw_gain(cfg, dist);
            const long long milli = std::llround(raw_gain * 1000.0);
            const double gain_arr = static_cast<double>(milli) / 1000.0;

            if (first) {
                min_milli = milli;
                max_milli = milli;
                first = false;
            } else {
                if (milli < min_milli) {
                    min_milli = milli;
                }
                if (milli > max_milli) {
                    max_milli = milli;
                }
            }

            std::cout << cfg_index << " " << dist << " "
                      << std::fixed << std::setprecision(3) << gain_arr << "\n";
        }

        const double ecart_arr = static_cast<double>(max_milli - min_milli) / 1000.0;
        std::cout << cfg_index << " ECART "
                  << std::fixed << std::setprecision(3) << ecart_arr << "\n";
    }

    return 0;
}