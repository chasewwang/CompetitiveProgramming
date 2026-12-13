#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("cardgame.in", "r", stdin);
    freopen("cardgame.out", "w", stdout);
    int n;
    cin >> n;
    vector<int> a1(n / 2), a2(n / 2);
    vector<bool> b(2 * n + 1, true);
    for (int i = 0; i < n; i++){
        int x;
        cin >> x;
        if (i < n / 2){
            a1[i] = x;
        }
        else {
            a2[i - n / 2] = x;
        }
        b[x] = false;
    }
    sort(a1.begin(), a1.end());
    sort(a2.begin(), a2.end());
    set<int> c1, c2;
    for (int i = n * 2; i >= 1; i--){
        if (b[i]){
            if (c1.size() < n / 2){
                c1.insert(i);
            }
            else {
                c2.insert(i);
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < n / 2; i++){
        if (*prev(c1.end()) < a1[i]){
            c1.erase(c1.begin());
        }
        else {
            c1.erase(c1.lower_bound(a1[i]));
            ans++;
        }
    }
    for (int i = 0; i < n / 2; i++){
        if (*c2.begin() > a2[i]){
            c2.erase(prev(c2.end()));
        }
        else {
            c2.erase(prev(c2.lower_bound(a2[i])));
            ans++;
        }
    }
    cout << ans << '\n';
}
