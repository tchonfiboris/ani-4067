#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

constexpr int BUF_SIZE = 128;

struct ResultatFormat {
    char t1[BUF_SIZE];
    bool garde;
    bool meme;
};

ResultatFormat tester_precision(float v, int k) {
    ResultatFormat res{};
    char t2[BUF_SIZE];

    std::snprintf(res.t1, BUF_SIZE, "%.*g", k, v);

    char* end_ptr = nullptr;
    float r = std::strtof(res.t1, &end_ptr);

    std::snprintf(t2, BUF_SIZE, "%.*g", k, r);

    res.garde = (r == v);
    res.meme = (std::strcmp(res.t1, t2) == 0);
    return res;
}

} // namespace

int main() {
    int N = 0;
    if (std::scanf("%d", &N) != 1) {
        return 0;
    }

    int six_perdus = 0;
    int six_diff = 0;
    int neuf_perdus = 0;
    int neuf_diff = 0;

    for (int i = 1; i <= N; ++i) {
        char token[BUF_SIZE];
        if (std::scanf("%127s", token) != 1) {
            break;
        }

        char* end_ptr = nullptr;
        float v = std::strtof(token, &end_ptr);

        ResultatFormat r6 = tester_precision(v, 6);
        ResultatFormat r9 = tester_precision(v, 9);

        if (!r6.garde) {
            ++six_perdus;
        }
        if (!r6.meme) {
            ++six_diff;
        }
        if (!r9.garde) {
            ++neuf_perdus;
        }
        if (!r9.meme) {
            ++neuf_diff;
        }

        std::printf(
            "%d %s %s %s %s %s %s\n",
            i,
            r6.t1,
            r6.garde ? "GARDE" : "PERDU",
            r6.meme ? "MEME" : "DIFFERENT",
            r9.t1,
            r9.garde ? "GARDE" : "PERDU",
            r9.meme ? "MEME" : "DIFFERENT"
        );
    }

    std::printf("SIX PERDUS %d DIFFERENTS %d\n", six_perdus, six_diff);
    std::printf("NEUF PERDUS %d DIFFERENTS %d\n", neuf_perdus, neuf_diff);

    return 0;
}
