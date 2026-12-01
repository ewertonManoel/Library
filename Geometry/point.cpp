int sgn(ll x) { return (x > 0) - (x < 0); }

struct pt {
    ll x, y;
    pt(ll x = 0, ll y = 0) : x(x), y(y) {}

    pt operator+(pt o) const { return pt(x + o.x, y + o.y); }
    pt operator-(pt o) const { return pt(x - o.x, y - o.y); }
    pt operator*(ll k) const { return pt(x * k, y * k); }

    ll dot(pt o) const { return x * o.x + y * o.y; }
    ll cross(pt o) const { return x * o.y - y * o.x; }
    ll cross(pt a, pt b) const { return (a.x - x) * (b.y - y) - (a.y - y) * (b.x - x); }

    ll dist2() const { return x * x + y * y; }
    double len() const { return hypot(x, y); }

    bool operator<(pt o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(pt o) const { return tie(x, y) == tie(o.x, o.y); }
    bool operator!=(pt o) const { return tie(x, y) != tie(o.x, o.y); }
};

int orientation(pt a, pt b, pt c) {
    return sgn((b - a).cross(c - a));
}

bool cw(pt a, pt b, pt c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}

bool ccw(pt a, pt b, pt c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o > 0 || (include_collinear && o == 0);
}
