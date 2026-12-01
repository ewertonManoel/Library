ll gray_code(ll n) {
    return n ^ (n >> 1);
}

ll inv_gray_code(ll g) {
    ll n = 0;
    for (; g; g >>= 1) n ^= g;
    return n;
}
