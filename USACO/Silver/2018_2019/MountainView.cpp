#include <bits/stdc++.h>
using namespace std;
struct coord{
    int x, y;
};
struct base{
    int l, r;
};
int main(){
    freopen("mountains.in", "r", stdin);
    freopen("mountains.out", "w", stdout);
    int n;
    cin >> n;
    vector<coord> a(n);
    for (int i = 0; i < n; i++){
        cin >> a[i].x >> a[i].y;
    }
    vector<base> b(n);
    for (int i = 0; i < n; i++){
        b[i].l = a[i].x - a[i].y;
        b[i].r = a[i].x + a[i].y;
    }
    sort(b.begin(), b.end(), [&](base p, base q){
        if (p.l != q.l) return p.l < q.l;
        else return p.r > q.r;
    });
    int r = INT_MIN;
    int cnt = 0;
    for (int i = 0; i < n; i++){
        if (b[i].r > r){
            r = b[i].r;
            cnt++;
        }
    }
    cout << cnt << '\n';
}
