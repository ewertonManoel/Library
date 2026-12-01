vector<pt> convex_hull(vector<pt> pts, bool include_collinear = false) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;

    pt p1 = pts[0], p2 = pts.back();
    vector<pt> up = {p1}, down = {p1};

    for (int i = 1; i < (int)pts.size(); i++) {
        if (i == (int)pts.size() - 1 || cw(p1, pts[i], p2, include_collinear)) {
            while (up.size() >= 2 && !cw(up[up.size() - 2], up.back(), pts[i], include_collinear)) {
                up.pop_back();
            }
            up.push_back(pts[i]);
        }
        if (i == (int)pts.size() - 1 || ccw(p1, pts[i], p2, include_collinear)) {
            while (down.size() >= 2 && !ccw(down[down.size() - 2], down.back(), pts[i], include_collinear)) {
                down.pop_back();
            }
            down.push_back(pts[i]);
        }
    }

    if (include_collinear && up.size() == pts.size()) return pts;

    vector<pt> hull = down;
    for (int i = (int)up.size() - 2; i > 0; i--) {
        hull.push_back(up[i]);
    }
    return hull;
}
