/*
12/31/2026

IOI '14 P2 - Wall
*/

#include <bits/stdc++.h>
using namespace std;
const int MN = 2000005, INF = 0x3f3f3f3f;
int a[MN], lo[MN * 4], hi[MN * 4];
int n, k;
void setnewval(int v, int l, int r){
    lo[v] = min(max(l, lo[v]), r);
    hi[v] = min(max(l, hi[v]), r);
}
void push(int v){
    if (lo[v] == 0 && hi[v] == INF) return;
    setnewval(v * 2, lo[v], hi[v]);
    setnewval(v * 2 + 1, lo[v], hi[v]);
    lo[v] = 0;
    hi[v] = INF;
}
void upd(int v, int l, int r, int ql, int qr, int lb, int rb){
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr){
        setnewval(v, lb, rb);
        return;
    }
    int mid = (l + r) / 2;
    push(v);
    upd(v * 2, l, mid, ql, qr, lb, rb);
    upd(v * 2 + 1, mid + 1, r, ql, qr, lb, rb);
}
void getans(int v, int l, int r){
    if (l == r){
        a[l] = min(max(lo[v], a[l]), hi[v]);
        return;
    }
    int mid = (l + r) / 2;
    push(v);
    getans(v * 2, l, mid);
    getans(v * 2 + 1, mid + 1, r);
}
void buildWall(int N, int K, int op[], int left[], int right[], int height[], int finalHeight[]){
    n = N;
    k = K;
    for (int i = 0; i < MN * 4; i++){
        hi[i] = INF;
        lo[i] = 0;
    }
    for (int i = 0; i < MN; i++) a[i] = 0;
    for (int i = 0; i < k; i++){
        int l = left[i], r = right[i], val = height[i];
        if (op[i] == 1) upd(1, 0, n - 1, l, r, val, INF);
        else upd(1, 0, n - 1, l, r, 0, val);
    }
    getans(1, 0, n - 1);
    for (int i = 0; i < n; i++) finalHeight[i] = a[i];
}
