#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 0x3f3f3f3f3f3f3f3f;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    ll n, m, k;
    cin >> n >> m >> k;
    set<pair<ll, ll>> s;
    s.insert({-INF, m});
    vector<pair<ll, ll>> a(n);
    for (ll i = 0; i < n; i++){
        cin >> a[i].first >> a[i].second;
        a[i].second = min(a[i].second, m);
    }
    sort(a.rbegin(), a.rend());
    ll ans = 0;
    deque<pair<ll, int>> d;
    d.push_back({INF, m});
    for (int i = 0; i < n; i++){
        int cnt = a[i].second;
        while (!d.empty() && d[0].first - k >= a[i].first && cnt > 0){
            if (d[0].second > cnt){
                d[0].second -= cnt;
                cnt = 0;
                break;
            }
            else {
                cnt -= d[0].second;
                d.pop_front();
            }
        }
        d.push_back({a[i].first, a[i].second - cnt});
        ans += a[i].second - cnt;
    }
    cout << ans << '\n';
}
