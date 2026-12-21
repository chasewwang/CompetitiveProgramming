/*
12/21/2026

USACO 2020 January Contest, Silver
Problem 1. Berry Picking
*/

#include <bits/stdc++.h>
using namespace std;

int n, k;
int a[1001];

int check(int v){
    vector<int> b;

    for (int i = 0; i < n; i++){
        int q = a[i] / v;
        int r = a[i] % v;
        for (int j = 0; j < q; j++){
            b.push_back(v);
        }
        b.push_back(r);
    }
    
    sort(b.rbegin(), b.rend());

    int sm = 0;
    for (int i = k / 2; i < min((int)b.size(), k); i++){
        sm += b[i];
    }
    return sm;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    freopen("berries.in", "r", stdin);
    freopen("berries.out", "w", stdout);

    cin >> n >> k;

    for (int i = 0; i < n; i++){
        cin >> a[i];
    }

    int ans = 0;
    for (int v = 1; v <= 1000; v++){
        ans = max(ans, check(v));
    }

    cout << ans << '\n';
}
