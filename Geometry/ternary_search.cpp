double ternary_search(double l, double r, auto f) {
    for (int it = 0; it < 100; it++) {
        double m1 = l + (r - l) / 3.0;
        double m2 = r - (r - l) / 3.0;
        if (f(m1) < f(m2)) r = m2;
        else l = m1;
    }
    return f((l + r) / 2.0);
}
