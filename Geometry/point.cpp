const double EPS = 1e-9;

template<typename T>
int sgn(T x) { return (x > 0) - (x < 0); }

template<typename T>
struct Point {
    T x, y;
    Point(T x = 0, T y = 0) : x(x), y(y) {}

    Point operator+(Point o) const { return Point(x + o.x, y + o.y); }
    Point operator-(Point o) const { return Point(x - o.x, y - o.y); }
    Point operator*(T k) const { return Point(x * k, y * k); }
    Point operator/(T k) const { return Point(x / k, y / k); }

    T dot(Point o) const { return x * o.x + y * o.y; }
    T cross(Point o) const { return x * o.y - y * o.x; }
    T cross(Point a, Point b) const { return (a - *this).cross(b - *this); }

    T dist2() const { return x * x + y * y; }
    double len() const { return hypot(x, y); }

    bool operator<(Point o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(Point o) const { return tie(x, y) == tie(o.x, o.y); }
    bool operator!=(Point o) const { return !(*this == o); }
};

using pt = Point<ll>;
using ptd = Point<double>;

template<typename T>
int orientation(Point<T> a, Point<T> b, Point<T> c) {
    return sgn((b - a).cross(c - a));
}

template<typename T>
bool cw(Point<T> a, Point<T> b, Point<T> c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}

template<typename T>
bool ccw(Point<T> a, Point<T> b, Point<T> c, bool include_collinear = false) {
    int o = orientation(a, b, c);
    return o > 0 || (include_collinear && o == 0);
}
