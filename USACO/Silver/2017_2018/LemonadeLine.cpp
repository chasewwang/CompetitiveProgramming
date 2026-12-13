#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    freopen("lemonade.in", "r", stdin);
    freopen("lemonade.out", "w", stdout);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    int len = 0, i = 0, j = n - 1;
    while (i <= j){
        if (len > a[i]){
            i++;
        }
        else {
            j--;
            len++;
        }
    }
    cout << len << '\n';
}
