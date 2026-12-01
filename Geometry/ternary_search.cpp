template<typename F>
double ternary_search(double l, double r, F f) {
    for (int it = 0; it < 100; it++) {
        double m1 = l + (r - l) / 3.0;
        double m2 = r - (r - l) / 3.0;
        if (f(m1) < f(m2)) r = m2;
        else l = m1;
    }
    return f((l + r) / 2.0);
}

template<typename F>
ll ternary_search_int(ll l, ll r, F f) {
    while (l < r) {
        ll mid = l + (r - l) / 2;
        if (f(mid) <= f(mid + 1)) r = mid;
        else l = mid + 1;
    }
    return f(l);
}
