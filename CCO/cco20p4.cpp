/*
12/26/2026

CCO '20 P4 - Travelling Salesperson
*/

#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int n, p[N];
bool g[N][N];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for (int i = 2; i <= n; i++){
        string s;
        cin >> s;
        s = '`' + s;
        for (int j = 1; j < i; j++){
            // 0: red
            // 1: blue
            int t = (s[j] == 'B');
            g[j][i] = t;
            g[i][j] = t;
        }
    }
    for (int s = 1; s <= n; s++){
        p[1] = s;
        int l = 2, r = n;
        for (int i = 1; i <= n; i++){
            if (s == i) continue;
            if (!g[s][i]) p[l++] = i;
            else p[r--] = i;
        }
        vector<vector<int>> ans(2);
        // 0: red starts
        // 1: blue starts
        bool f = g[s][p[2]];
        ans[f].push_back(p[2]);
        for (int i = 3; i <= n; i++){
            int j = p[i];
            if (g[j][ans[f].back()] == f){
                ans[f].push_back(j);
                if (!ans[!f].empty() && g[j][ans[!f].back()] == f){
                    ans[f].push_back(ans[!f].back());
                    ans[!f].pop_back();
                }
            }
            else {
                ans[!f].push_back(ans[f].back());
                ans[f].pop_back();
                if (!ans[f].empty()){
                    if (g[ans[f].back()][j] == f) ans[f].push_back(j);
                    else ans[!f].push_back(j);
                }
                else {
                    if (g[s][j] == f) ans[f].push_back(j);
                    else {
                        ans[!f].push_back(j);
                        f = !f;
                        reverse(ans[f].begin(), ans[f].end());
                    }
                }
            }
        }
        cout << n << '\n' << s;
        for (int x : ans[f]) cout << ' ' << x;
        for (int i = (int)ans[!f].size() - 1; i >= 0; i--) cout << ' ' << ans[!f][i];
        cout << '\n';
    }
}
