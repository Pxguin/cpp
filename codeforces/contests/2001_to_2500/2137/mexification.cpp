#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    int n, k; cin >> n >> k;
    std::vector<int> a(n);

    for (int i=0;i<n;i++) {
        cin >> a[i];
    }

    int last1=-1, last2=-1, nonstatic;
    ll ans = 0;
    for (int z=0;z<5 && k>0;z++) {
        vector<int> cnt(n+2,0);
        for (int i=0;i<n;i++) {
            cnt[a[i]]++;
        }
        int mex = n+1;
        for (int i=0;i<=n+1;i++) {
            if (cnt[i]==0) {mex = i; break;}
        }
        nonstatic = 0;
        ans = 0;

        for (int i=0;i<n;i++) {
            if (cnt[a[i]]!=1 || a[i]>mex) {
                nonstatic++;
                a[i] = mex;
            } else {
                ans += a[i];
            }
        }
        k--;
        last1 = mex;
        swap(last1,last2);
    }

    if (last1!=last2) {
        ans += (k%2 ? last1 : last2)*(ll)nonstatic;
    }
    cout << ans << '\n';
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}