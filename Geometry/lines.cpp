bool on_line(pt a, pt b, pt p) {
    return (b - a).cross(p - a) == 0;
}

bool on_segment(pt a, pt b, pt p) {
    return (b - a).cross(p - a) == 0 && (a - p).dot(b - p) <= 0;
}

bool seg_intersect(pt a, pt b, pt c, pt d) {
    int o1 = orientation(a, b, c), o2 = orientation(a, b, d);
    int o3 = orientation(c, d, a), o4 = orientation(c, d, b);
    if (o1 != o2 && o3 != o4) return true;
    return (o1 == 0 && on_segment(a, b, c)) ||
           (o2 == 0 && on_segment(a, b, d)) ||
           (o3 == 0 && on_segment(c, d, a)) ||
           (o4 == 0 && on_segment(c, d, b));
}

template<typename T>
double dist_point_line(Point<T> a, Point<T> b, Point<T> p) {
    if (a == b) return (p - a).len();
    return abs((b - a).cross(p - a)) / (b - a).len();
}

template<typename T>
double dist_point_seg(Point<T> a, Point<T> b, Point<T> p) {
    if (a == b) return (p - a).len();
    if ((b - a).dot(p - a) <= 0) return (p - a).len();
    if ((a - b).dot(p - b) <= 0) return (p - b).len();
    return dist_point_line(a, b, p);
}
