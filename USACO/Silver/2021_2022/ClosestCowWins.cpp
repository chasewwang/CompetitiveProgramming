/*
12/21/2026

USACO 2021 December Contest, Silver
Problem 1. Closest Cow Wins
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int k, m, n;
    cin >> k >> m >> n;

    vector<pair<int, int>> a(k);
    vector<ll> f(m);

    for (int i = 0; i < k; i++){
        cin >> a[i].first >> a[i].second;
    }
    for (int i = 0; i < m; i++){
        cin >> f[i];
    }
    sort(a.begin(), a.end());
    sort(f.begin(), f.end());

    vector<ll> b;
    int idx = 0;

    ll sm = 0;
    while (idx < k && a[idx].first < f[0]){
        sm += a[idx].second;
        idx++;
    }
    b.push_back(sm);

    for (int i = 0; i < m - 1; i++){
        int l = idx;
        ll tot = 0;

        while (idx < k && a[idx].first < f[i + 1]){
            tot += a[idx].second;
            idx++;
        }

        int r = idx;
        ll best = 0, cur = 0;
        int j = l;

        for (int k = l; k < r; k++){
            cur += a[k].second;
            while (2LL * (a[k].first - a[j].first) >= f[i + 1] - f[i]){
                cur -= a[j].second;
                j++;
            }
            best = max(best, cur);
        }

        b.push_back(best);
        b.push_back(tot - best);
    }

    sm = 0;
    while (idx < k){
        sm += a[idx].second;
        idx++;
    }
    b.push_back(sm);

    sort(b.rbegin(), b.rend());
    ll ans = 0;
    for (int i = 0; i < n && i < (int)b.size(); i++){
        ans += b[i];
    }
    cout << ans << '\n';
}
