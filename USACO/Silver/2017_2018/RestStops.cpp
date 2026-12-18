#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("reststops.in", "r", stdin);
    freopen("reststops.out", "w", stdout);
    int l, n, rf, rb;
    cin >> l >> n >> rf >> rb;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++){
        cin >> a[i].second >> a[i].first;
    }
    sort(a.rbegin(), a.rend());
    vector<pair<int, int>> b;
    int cur = -1;
    for (int i = 0; i < n; i++){
        if (a[i].second > cur){
            cur = a[i].second;
            b.push_back(a[i]);
        }
    }
    ll ans = 1LL * (1LL * rf * b[0].second - 1LL * rb * b[0].second) * b[0].first;
    for (int i = 1; i < b.size(); i++){
        int time = b[i].second - b[i - 1].second;
        ans += 1LL * (1LL * rf * time - 1LL * rb * time) * b[i].first;
    }
    cout << ans << '\n';
}
