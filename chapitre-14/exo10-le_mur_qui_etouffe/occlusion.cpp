#include <cmath>
#include <iostream>
#include <vector>

namespace {

struct Point2D {
    long long x;
    long long z;
};

struct Segment2D {
    Point2D a;
    Point2D b;
};

__int128 cross_prod(Point2D p, Point2D q, Point2D r) {
    const __int128 qx = static_cast<__int128>(q.x) - static_cast<__int128>(p.x);
    const __int128 qz = static_cast<__int128>(q.z) - static_cast<__int128>(p.z);
    const __int128 rx = static_cast<__int128>(r.x) - static_cast<__int128>(p.x);
    const __int128 rz = static_cast<__int128>(r.z) - static_cast<__int128>(p.z);
    return qx * rz - qz * rx;
}

bool on_segment(Point2D p, Point2D q, Point2D r) {
    const __int128 min_x = (p.x < r.x) ? static_cast<__int128>(p.x) : static_cast<__int128>(r.x);
    const __int128 max_x = (p.x > r.x) ? static_cast<__int128>(p.x) : static_cast<__int128>(r.x);
    const __int128 min_z = (p.z < r.z) ? static_cast<__int128>(p.z) : static_cast<__int128>(r.z);
    const __int128 max_z = (p.z > r.z) ? static_cast<__int128>(p.z) : static_cast<__int128>(r.z);
    const __int128 qx = static_cast<__int128>(q.x);
    const __int128 qz = static_cast<__int128>(q.z);
    return qx >= min_x && qx <= max_x && qz >= min_z && qz <= max_z;
}

int orientation_sign(Point2D p, Point2D q, Point2D r) {
    const __int128 cp = cross_prod(p, q, r);
    if (cp > 0) {
        return 1;
    }
    if (cp < 0) {
        return -1;
    }
    return 0;
}

bool segments_intersect(Point2D p1, Point2D q1, Point2D p2, Point2D q2) {
    const int o1 = orientation_sign(p1, q1, p2);
    const int o2 = orientation_sign(p1, q1, q2);
    const int o3 = orientation_sign(p2, q2, p1);
    const int o4 = orientation_sign(p2, q2, q1);

    if (o1 != o2 && o3 != o4) {
        return true;
    }
    if (o1 == 0 && on_segment(p1, p2, q1)) {
        return true;
    }
    if (o2 == 0 && on_segment(p1, q2, q1)) {
        return true;
    }
    if (o3 == 0 && on_segment(p2, p1, q2)) {
        return true;
    }
    if (o4 == 0 && on_segment(p2, q1, q2)) {
        return true;
    }
    return false;
}

bool ray_blocked_by_any_wall(Point2D listener, Point2D target, const std::vector<Segment2D>& walls) {
    for (const Segment2D& w : walls) {
        if (segments_intersect(listener, target, w.a, w.b)) {
            return true;
        }
    }
    return false;
}

long long abs_ll(long long v) {
    return (v < 0) ? -v : v;
}

} // namespace

int main() {
    long long e, sx, sz;
    if (!(std::cin >> e >> sx >> sz)) {
        return 0;
    }

    int W;
    if (!(std::cin >> W)) {
        return 0;
    }

    std::vector<Segment2D> walls(static_cast<size_t>(W));
    for (int i = 0; i < W; ++i) {
        std::cin >> walls[static_cast<size_t>(i)].a.x
                 >> walls[static_cast<size_t>(i)].a.z
                 >> walls[static_cast<size_t>(i)].b.x
                 >> walls[static_cast<size_t>(i)].b.z;
    }

    int N;
    if (!(std::cin >> N)) {
        return 0;
    }

    const Point2D targets[3] = {
        {sx, sz},
        {sx + e, sz},
        {sx, sz + e}
    };

    bool has_prev = false;
    long long prev_v1 = 0;
    long long prev_v3 = 0;
    long long max_jump_1 = 0;
    long long max_jump_3 = 0;

    for (int i = 1; i <= N; ++i) {
        Point2D listener{};
        std::cin >> listener.x >> listener.z;

        const bool r0_blocked = ray_blocked_by_any_wall(listener, targets[0], walls);
        const bool r1_blocked = ray_blocked_by_any_wall(listener, targets[1], walls);
        const bool r2_blocked = ray_blocked_by_any_wall(listener, targets[2], walls);

        const long long b1 = r0_blocked ? 1LL : 0LL;
        const long long b3 = (r0_blocked ? 1LL : 0LL) +
                             (r1_blocked ? 1LL : 0LL) +
                             (r2_blocked ? 1LL : 0LL);

        const long long v1 = 1000LL - 700LL * b1;
        const long long c1 = 1000LL - 900LL * b1;

        const double v3_exact = 1000.0 - (700.0 * static_cast<double>(b3)) / 3.0;
        const long long v3 = std::llround(v3_exact);
        const long long c3 = 1000LL - 300LL * b3;

        if (has_prev) {
            const long long jump1 = abs_ll(v1 - prev_v1);
            const long long jump3 = abs_ll(v3 - prev_v3);
            if (jump1 > max_jump_1) {
                max_jump_1 = jump1;
            }
            if (jump3 > max_jump_3) {
                max_jump_3 = jump3;
            }
        }
        prev_v1 = v1;
        prev_v3 = v3;
        has_prev = true;

        std::cout << i << " UN " << b1 << " " << v1 << " " << c1
                  << " TROIS " << b3 << " " << v3 << " " << c3 << "\n";
    }

    std::cout << "SAUT_MAX UN " << max_jump_1 << " TROIS " << max_jump_3 << "\n";

    return 0;
}