#include <bits/stdc++.h>
using namespace std;
int findSample(int n, int confidence[], int host[], int protocol[]){
    int ans = 0;
    for (int u = n - 1; u >= 1; u--){
        int p = host[u];
        if (protocol[u] == 0){
            ans += confidence[u];
            confidence[p] -= confidence[u];
            if (confidence[p] < 0) confidence[p] = 0;
        }
        else if (protocol[u] == 1){
            confidence[p] += confidence[u];
        }
        else {
            confidence[p] = max(confidence[p], confidence[u]);
        }
    }
    ans += confidence[0];
    return ans;
}
// int main(){
//     int _[] = {13, 3, 6, 20, 10, 15};
//     int __[] = {-1, 0, 0, 1, 2, 0};
//     int ___[] = {-1, 0, 1, 2, 1, 0};
//     cout << findSample(6, _, __, ___); // 35
// }
