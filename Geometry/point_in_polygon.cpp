bool in_triangle(pt a, pt b, pt c, pt p) {
    ll s1 = abs((b - a).cross(c - a));
    if (s1 == 0) {
        return on_segment(a, b, p) || on_segment(b, c, p) || on_segment(c, a, p);
    }
    ll s2 = abs((p - a).cross(p - b)) + abs((p - b).cross(p - c)) + abs((p - c).cross(p - a));
    return s1 == s2;
}

bool in_convex_polygon(const vector<pt>& poly, pt p, bool strict = false) {
    int n = poly.size();
    if (n == 0) return false;
    if (n == 1) return !strict && poly[0] == p;
    if (n == 2) return !strict && on_segment(poly[0], poly[1], p);

    pt v1 = poly[1] - poly[0], vn = poly[n - 1] - poly[0], vp = p - poly[0];
    if (strict) {
        if (v1.cross(vp) <= 0 || vn.cross(vp) >= 0) return false;
    }
    else {
        if (v1.cross(vp) < 0 || vn.cross(vp) > 0) return false;
    }

    int l = 1, r = n - 1;
    while (r - l > 1) {
        int mid = l + (r - l) / 2;
        if ((poly[mid] - poly[0]).cross(vp) >= 0) l = mid;
        else r = mid;
    }

    ll c = (poly[l + 1] - poly[l]).cross(p - poly[l]);
    return strict ? c > 0 : c >= 0;
}

bool in_concave_polygon(const vector<pt>& poly, pt p, bool strict = false) {
    int n = poly.size();
    if (n == 0) return false;
    if (n == 1) return !strict && poly[0] == p;

    bool inside = false;
    for (int i = 0; i < n; i++) {
        pt a = poly[i], b = poly[(i + 1) % n];
        if (on_segment(a, b, p)) return !strict;
        if (a.y > b.y) swap(a, b);
        if (a.y <= p.y && p.y < b.y && (b - a).cross(p - a) > 0) {
            inside = !inside;
        }
    }
    return inside;
}
