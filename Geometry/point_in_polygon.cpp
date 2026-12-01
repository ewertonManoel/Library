int in_triangle(pt a, pt b, pt c, pt p) {
    ll s1 = abs(a.cross(b, c));
    if (s1 == 0) {
        bool on = (a.cross(b, p) == 0 && (a - p).dot(b - p) <= 0) ||
                  (b.cross(c, p) == 0 && (b - p).dot(c - p) <= 0) ||
                  (c.cross(a, p) == 0 && (c - p).dot(a - p) <= 0);
        return on ? 0 : -1;
    }
    ll a1 = abs(p.cross(a, b));
    ll a2 = abs(p.cross(b, c));
    ll a3 = abs(p.cross(c, a));
    if (a1 + a2 + a3 != s1) return -1;
    return (a1 == 0 || a2 == 0 || a3 == 0) ? 0 : 1;
}

int in_convex_polygon(const vector<pt>& poly, pt p) {
    int n = poly.size();
    if (n == 0) return -1;
    if (n == 1) return poly[0] == p ? 0 : -1;
    if (n == 2) {
        return (poly[0].cross(poly[1], p) == 0 && (poly[0] - p).dot(poly[1] - p) <= 0) ? 0 : -1;
    }

    ll c1 = poly[0].cross(poly[1], p);
    ll cn = poly[0].cross(poly[n - 1], p);
    if (c1 < 0 || cn > 0) return -1;
    if (c1 == 0) return (poly[0] - p).dot(poly[1] - p) <= 0 ? 0 : -1;
    if (cn == 0) return (poly[0] - p).dot(poly[n - 1] - p) <= 0 ? 0 : -1;

    int l = 1, r = n - 1;
    while (r - l > 1) {
        int mid = l + (r - l) / 2;
        if (poly[0].cross(poly[mid], p) >= 0) l = mid;
        else r = mid;
    }

    ll c = poly[l].cross(poly[l + 1], p);
    if (c < 0) return -1;
    return c == 0 ? 0 : 1;
}

int in_any_polygon(const vector<pt>& poly, pt p) {
    int n = poly.size();
    if (n == 0) return -1;
    if (n == 1) return poly[0] == p ? 0 : -1;

    bool inside = false;
    for (int i = 0; i < n; i++) {
        pt a = poly[i], b = poly[(i + 1) % n];
        if (a.cross(b, p) == 0 && (a - p).dot(b - p) <= 0) return 0;
        if (a.y > b.y) swap(a, b);
        if (a.y <= p.y && p.y < b.y && a.cross(b, p) > 0) {
            inside = !inside;
        }
    }
    return inside ? 1 : -1;
}
