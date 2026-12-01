int half(pt p) {
    if (p.x == 0 && p.y == 0) return -1;
    return p.y < 0 || (p.y == 0 && p.x < 0);
}

bool cmp_ang(pt p, pt q) {
    int hp = half(p), hq = half(q);
    if (hp != hq) return hp < hq;
    ll c = p.cross(q);
    if (c != 0) return c > 0;
    return p.dist2() < q.dist2();
}

void polar_sort(vector<pt>& v, pt o = {0, 0}) {
    sort(v.begin(), v.end(), [&](pt a, pt b) {
        return cmp_ang(a - o, b - o);
    });
}
