/*
1/1/2027

USACO 2018 December Contest, Silver
Problem 2. Convention II
*/

#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("convention2.in", "r", stdin);
    freopen("convention2.out", "w", stdout);
    int n;
    cin >> n;
    vector<array<int, 3>> a(n);
    for (int i = 0; i < n; i++){
        a[i][1] = i;
        cin >> a[i][0] >> a[i][2];
    }
    sort(a.begin(), a.end());
    int t = 0, idx = 1, ans = 0;
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;
    pq.push({a[0][1], a[0][0], a[0][2]});
    while (idx < n || !pq.empty()){
        auto [id, entertime, tot] = pq.top();
        pq.pop();
        ans = max(ans, t - entertime);
        t = max(t, entertime) + tot;
        while (idx < n && a[idx][0] <= t){
            pq.push({a[idx][1], a[idx][0], a[idx][2]});
            idx++;
        }
        if (idx < n && pq.empty()){
            pq.push({a[idx][1], a[idx][0], a[idx][2]});
            idx++;
        }
    }
    cout << ans << '\n';
}
