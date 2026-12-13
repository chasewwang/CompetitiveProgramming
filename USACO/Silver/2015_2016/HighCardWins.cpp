#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("highcard.in", "r", stdin);
    freopen("highcard.out", "w", stdout);
    int n;
    cin >> n;
    vector<bool> a(n * 2 + 1, true);
    vector<int> b(n);
    for (int i = 0; i < n; i++){
        cin >> b[i];
        a[b[i]] = false;
    }
    set<int> c;
    for (int i = 1; i <= n * 2; i++){
        if (a[i]){
            c.insert(i);
        }
    }
    int ans = 0;
    for (int i = 0; i < n; i++){
        if (*prev(c.end()) < b[i]){
            c.erase(*c.begin());
        }
        else {
            c.erase(c.lower_bound(b[i]));
            ans++;
        }
    }
    cout << ans << '\n';
}
