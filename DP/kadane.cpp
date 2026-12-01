vector<ll> v_kadane;
vector<vector<ll>> dp;

ll kadane_dp(int i, bool started) {
    if (i == (int)v_kadane.size()) return started ? 0 : -INF;
    if (dp[i][started] != -INF - 1) return dp[i][started];

    ll take = v_kadane[i] + kadane_dp(i + 1, 1);
    if (!started) {
        ll skip = kadane_dp(i + 1, started);
        return dp[i][started] = max(take, skip);
    }
    else {
        ll stop = 0;
        return dp[i][started] = max(take, stop);
    }
}

ll kadane(vector<ll>& a) {
    v_kadane = a;
    dp.assign(v_kadane.size(), vector<ll>(2, -INF - 1));
    return kadane_dp(0, 0);
}
