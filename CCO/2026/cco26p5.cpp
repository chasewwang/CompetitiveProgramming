// CCO '26 P5 - Tree Traversals

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = (int)1e9 + 7;
const int MM = (int)5e5 + 5;
const int L = 20;

ll fact[MM], invfact[MM];
ll dep[MM], maxd;
ll in[MM], out[MM];
ll idx;
vector<vector<ll>> adj, depv, up;

ll bpow(ll b, ll p){
    ll r = 1;
    while (p){
        if (p & 1){
            r = (r * b) % MOD;
        }
        b = (b * b) % MOD;
        p >>= 1;
    }
    return r;
}

void dfs(int u, int p){
    in[u] = ++idx;

    if (u == 1){
        dep[u] = 0;
    }
    else {
        dep[u] = dep[p] + 1;
    }

    depv[dep[u]].push_back(u);

    up[u][0] = p;
    for (int i = 1; i <= L; i++){
        up[u][i] = up[up[u][i - 1]][i - 1];
    }

    for (int v : adj[u]){
        if (v != p){
            dfs(v,u);
        }
    }

    out[u] = idx;
}
int lca(int u, int v){

    if (dep[u] < dep[v]){
        swap(u, v);
    }
    int d = dep[u] - dep[v];

    for (int i = 0; i <= L; i++){
        if (d & (1 << i)){
            u = up[u][i];
        }
    }

    if (u == v){
        return u;
    }

    for (int j = L; j >= 0; j--){
        if (up[u][j] != up[v][j]){
            u = up[u][j];
            v = up[v][j];
        }
    }
    return up[u][0];
}

void solve(){
    int n, q;
    cin >> n >> q;
    idx = 0;
    adj.assign(n + 1, vector<ll>());
    depv.assign(n + 1, vector<ll>());
    up.assign(n + 1, vector<ll>(L + 1, 1));

    for (int i = 0; i < n - 1; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1, 1);

    maxd = 0;
    for (int i = 1; i <= n; i++) maxd = max(maxd, dep[i]);
    vector<ll> ans(2 * n + 5, 1);
    vector<ll> lcad(maxd + 1);

    for (int i = maxd; i > 0; i--){
        ans[n] = (ans[n] * fact[depv[i].size()]) % MOD;
        int r = up[depv[i][0]][0];
        for (int j = 1; j < depv[i].size(); j++){
            r = lca(r, depv[i][j]);
        }
        lcad[i] = r;
        if (depv[i].size()>1){
            ans[2 * (i - dep[r]) - 1] = 0;
        }
        if (i == maxd){
            continue;
        }

        int u = lcad[i + 1];
        for (int p = L; p >= 0; p--){
            if (dep[up[u][p]] > dep[r]){
                u = up[u][p];
            }
        }
        int cnt = 0;
        for (int v : depv[i]){
            if (in[u] <= in[v] && out[u] >= out[v]){
                cnt++;
            }
        }
        ans[2 * (i - dep[r])] = (ans[2 * (i - dep[r])] * ((invfact[depv[i].size()] * cnt) % MOD) % MOD) * fact[depv[i].size() - 1] % MOD;
    }

    for (int i = n - 1; i >= 0; i--){
        ans[i] = (ans[i] * ans[i + 1]) % MOD;
    }
    for (int i = 0; i < q; i++){
        int ki;
        cin >> ki;
        cout << ans[ki] << " \n"[i == q - 1];
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    fact[0] = 1;
    for (int i = 1; i < MM; i++){
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    invfact[MM - 1] = bpow(fact[MM - 1], MOD - 2);
    for (int i = MM - 2; i >= 0; i--){
        invfact[i] = (invfact[i + 1] *(i + 1)) % MOD;
    }
    int tc;
    cin >> tc;
    while (tc--){
        solve();
    }
}
