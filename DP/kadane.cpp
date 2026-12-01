vector<ll> v_kadane;
vector<vector<ll>> dp;
vector<vector<bool>> vis;

ll kadane_dp(int i, bool started) {
    if (i == (int)v_kadane.size()) return started ? 0 : -INF;
    if (vis[i][started]) return dp[i][started];
    vis[i][started] = true;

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
    dp.assign(v_kadane.size(), vector<ll>(2, 0));
    vis.assign(v_kadane.size(), vector<bool>(2, false));
    return kadane_dp(0, 0);
}
