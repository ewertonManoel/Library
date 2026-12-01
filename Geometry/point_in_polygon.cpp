bool in_triangle(pt a, pt b, pt c, pt p) {
    ll s1 = abs(a.cross(b, c));
    ll s2 = abs(p.cross(a, b)) + abs(p.cross(b, c)) + abs(p.cross(c, a));
    return s1 == s2;
}

bool in_convex_polygon(const vector<pt>& poly, pt p, bool strict = false) {
    int n = poly.size();
    if (n == 0) return false;
    if (n == 1) return !strict && poly[0] == p;
    if (n == 2) {
        return !strict && poly[0].cross(poly[1], p) == 0 && (poly[0] - p).dot(poly[1] - p) <= 0;
    }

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

    ll c = poly[l].cross(poly[l + 1], p);
    return strict ? c > 0 : c >= 0;
}

bool in_any_polygon(const vector<pt>& poly, pt p, bool strict = false) {
    int n = poly.size();
    if (n == 0) return false;
    if (n == 1) return !strict && poly[0] == p;

    bool inside = false;
    for (int i = 0; i < n; i++) {
        pt a = poly[i], b = poly[(i + 1) % n];
        if (a.cross(b, p) == 0 && (a - p).dot(b - p) <= 0) return !strict;
        if (a.y > b.y) swap(a, b);
        if (a.y <= p.y && p.y < b.y && a.cross(b, p) > 0) {
            inside = !inside;
        }
    }
    return inside;
}
