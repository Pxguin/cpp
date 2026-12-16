#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    int n; cin >> n;
    std::vector<int> a(n);
    vector<vector<int>> cnt(n+1);
    vector<int> b(n);

    for (int i=0;i<n;i++) {
        cin >> a[i];
        cnt[a[i]].push_back(i);
    }
    
    int x = 1;
    for (int i=1;i<=n;i++) {
        if (cnt[i].size()%i==0) {
            for (int j=0;j<cnt[i].size();j+=i) {
                for (int k=j;k<j+i;k++) {
                    b[cnt[i][k]] = x;    
                } x++;
            }
        } else {cout << -1 << '\n'; return;}
    }
    for (int i=0;i<n;i++) {
        cout << b[i] << ' ';
    } cout << '\n';
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
