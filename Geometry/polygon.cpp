ll polygon_area2(const vector<pt>& poly) {
    ll area = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        area += poly[i].cross(poly[(i + 1) % n]);
    }
    return abs(area);
}

struct ShoelacePS {
    int n;
    vector<pt> poly;
    vector<ll> ps;

    ShoelacePS(const vector<pt>& p = {}) : n(p.size()), poly(p), ps(n + 1, 0) {
        for (int i = 0; i < n; i++) {
            ps[i + 1] = ps[i] + poly[i].cross(poly[(i + 1) % n]);
        }
    }

    ll query(int l, int r) {
        ll val = (l <= r) ? (ps[r] - ps[l]) : (ps[n] - ps[l] + ps[r]);
        return abs(val + poly[r].cross(poly[l]));
    }
};

bool is_convex(const vector<pt>& poly) {
    int n = poly.size();
    if (n < 3) return false;
    bool has_pos = false, has_neg = false;
    for (int i = 0; i < n; i++) {
        int o = orientation(poly[i], poly[(i + 1) % n], poly[(i + 2) % n]);
        if (o > 0) has_pos = true;
        if (o < 0) has_neg = true;
    }
    return !(has_pos && has_neg);
}
