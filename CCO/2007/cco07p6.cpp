// CCO '07 P6 - Road Construction

#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<vector<int>> adj;
vector<int> low, vv, conv;
vector<bool> vis;
int o = 0, cnt = 0;
stack<int> st;
void dfs(int u, int p){
    low[u] = ++o;
    vv[u] = o;
    st.push(u);
    vis[u] = true;
    for (int v : adj[u]){
        if (v == p) continue;
        if (!vv[v]){
            dfs(v, u);
            low[u] = min(low[u], low[v]);
        }
        else if (vis[v]){
            low[u] = min(low[u], vv[v]);
        }
    }
    if (low[u] == vv[u]){
        while (true){
            int v = st.top();
            st.pop();
            vis[v] = false;
            conv[v] = cnt;
            if (v == u) break;
        }
        cnt++;
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    adj.assign(n + 1, vector<int>());
    low.assign(n + 1, 0);
    vv.assign(n + 1, 0);
    vis.assign(n + 1, false);
    conv.resize(n + 1);
    for (int i = 0; i < m; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1, -1);
    vector<int> deg(cnt);
    for (int u = 1; u <= n; u++){
        for (int v : adj[u]){
            if (conv[u] != conv[v]){
                deg[conv[u]]++;
                deg[conv[v]]++;
            }
        }
    }
    for (int i = 0; i < cnt; i++) deg[i] /= 2;
    int a = 0;
    for (int i = 0; i < cnt; i++){
        if (deg[i] == 1) a++;
    }
    cout << (a + 1) / 2 << '\n';
}
