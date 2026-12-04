#include <bits/stdc++.h>
using namespace std;
const int MM = 50005;
int n, k;
vector<int> a;
bool check(int m){
    int cnt = 0;
    for (int i = 0; i < n; i++){
        int cur = a[i];
        while (i + 1 < n && a[i + 1] <= cur + 2 * m) i++;
        cnt++;
    }
    return (cnt <= k);
}
int main(){
    freopen("angry.in", "r", stdin);
    freopen("angry.out", "w", stdout);
    cin >> n >> k;
    a.resize(n);
    for (int i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    int l = 1, r = 1000000000, ans = 1000000000;
    while (l <= r){
        int mid = l + (r - l) / 2;
        if (check(mid)){
            ans = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }
    cout << ans << '\n';
}
