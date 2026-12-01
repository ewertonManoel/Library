int sweep_line(vector<pair<ll, ll>>& segs) {
    vector<pair<ll, int>> events;
    events.reserve(2 * segs.size());

    for (auto [l, r] : segs) {
        events.push_back({l, 1});
        events.push_back({r + 1, -1});
    }
    sort(events.begin(), events.end());

    int cur = 0, ans = 0;
    for (auto [x, type] : events) {
        cur += type;
        ans = max(ans, cur);
    }
    return ans;
}
