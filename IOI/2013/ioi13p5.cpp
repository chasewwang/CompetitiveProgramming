/*
12/21/2026

IOI '13 P5 - Robots
*/

#include <bits/stdc++.h>
using namespace std;
const int MV = 50005;
int x[MV], y[MV];
vector<pair<int, int>> toys;
int a, b, t;
bool check(int k){
    priority_queue<int, vector<int>> pq;
    int idx = 0;
    for (int i = 0; i < a; i++){
        while (idx < t && toys[idx].first < x[i]){
            pq.push({toys[idx].second});
            idx++;
        }
        for (int j = 0; j < k && !pq.empty(); j++){
            pq.pop();
        }
    }
    while (idx < t){
        pq.push(toys[idx].second);
        idx++;
    }
    for (int i = b - 1; i >= 0; i--){
        for (int j = 0; j < k && !pq.empty(); j++){
            if (pq.top() >= y[i]){
                return false;
            }
            pq.pop();
        }
    }
    return pq.empty();
}
int putaway(int A, int B, int T, int X[], int Y[], int W[], int S[]){
    a = A;
    b = B;
    t = T;
    toys.resize(t);
    for (int i = 0; i < a; i++){
        x[i] = X[i];
    }
    for (int i = 0; i < b; i++){
        y[i] = Y[i];
    }
    sort(x, x + a);
    sort(y, y + b);
    bool impossible = false;
    for (int i = 0; i < t; i++){
        toys[i].first = W[i];
        toys[i].second = S[i];
        if (toys[i].first >= x[a - 1] && toys[i].second >= y[b - 1]){
            impossible = true;
        }
    }
    sort(toys.begin(), toys.end());
    if (impossible){
        return -1;
    }
    int lo = 1, hi = t, ans = t;
    while (lo <= hi){
        int mid = lo + (hi - lo) / 2;
        if (check(mid)){
            hi = mid - 1;
            ans = mid;
        }
        else {
            lo = mid + 1;
        }
    }
    return ans;
}
