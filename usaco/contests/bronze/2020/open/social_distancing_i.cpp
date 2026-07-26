#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    freopen("socdist1.in","r",stdin);
    freopen("socdist1.out","w",stdout);
    
    int n; cin >> n;
    int df = n-1, de = n-1, d1 = -50, d2 = -50, dm = 1e5, last = -1e5;
    for (int i=0;i<n;i++) {
        char c; cin >> c;
        if (c=='1') {
            if (last<0) {df = i;}
            else {
                int d = i-last;
                if (d>=d1) {
                    d2 = d1; // d1, d2: first and second largest gaps
                    d1 = d;
                } else if (d>d2) {
                    d2 = d;
                }
                dm = min(dm,d); // dm: minimum existing gap
            }
            last = i;
        }
    }
    if (last>=0) {de = n-last-1;} // df, de: gaps at front and end

    int ans = 0;
    ans = max(ans, min(df,de)); // both on ends
    ans = max(ans, min(max(df,de),d1/2)); // one on end
    ans = max(ans, (max(df,de))/2); // both on one end
    ans = max(ans, min(d1,d2)/2); // both in gaps
    ans = max(ans, d1/3); // both in same gap
    ans = min(dm, ans);

    cout << ans << '\n';
}