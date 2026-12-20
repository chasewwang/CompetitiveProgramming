#include <bits/stdc++.h>
using namespace std;
const int MV = 1100005, INF = 0x3f3f3f3f;
int n, a[MV], most[MV], least[MV];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n;
    for (int i = 1; i <= n; i++){
        cin >> a[i];
        most[i] = INF;
        least[i] = 0;
    }
    stack<int> st;
    for (int i = 1; i <= n; i++){
        while (!st.empty() && a[st.top()] > a[i]){
            most[st.top()] = i - 1;
            st.pop();
        }
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n; i >= 1; i--){
        while (!st.empty() && a[st.top()] < a[i]){
            least[st.top()] = i + 1;
            st.pop();
        }
        st.push(i);
    }
    vector<vector<int>> b(n * 2 + 7);
    for (int i = 1; i <= n; i++){
        b[a[i] - i + n].push_back(i);
    }
    vector<pair<int, int>> cand;
    for (auto &p : b){
        int sz = p.size();
        for (int i = 0; i < sz - 1; i++){
            for (int j = i + 1; j < sz; j++){
                if (most[p[i]] < p[j]) break;
                if (least[p[j]] <= p[i]){
                    cand.push_back({p[i], p[j]});
                    break;
                }
            }
        }
    }
    sort(cand.begin(), cand.end());
    vector<pair<int, int>> ans;
    int minr = INF;
    for (int i = (int)cand.size() - 1; i >= 0; i--){
        int r = cand[i].second;
        if (r < minr){
            ans.push_back(cand[i]);
            minr = r;
        }
    }
    cout << ans.size() << '\n';
    for (int i = (int)ans.size() - 1; i >= 0; i--){
        cout << ans[i].first << ' ' << ans[i].second << '\n';
    }
}
