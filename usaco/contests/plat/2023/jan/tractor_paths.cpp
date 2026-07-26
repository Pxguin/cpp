#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX_N = 2e5, l2 = 19;
int l[MAX_N+1], r[MAX_N+1];
int ps[MAX_N+1];
int lift_r[l2][MAX_N+1], lift_l[l2][MAX_N+1];
ll ps_r[l2][MAX_N+1], ps_l[l2][MAX_N+1];

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    
    int n, q; cin >> n >> q;

    int lc = 0, rc = 0;
    for (int i=0;i<2*n;i++) {
        char c; cin >> c;
        if (c=='L') {l[++lc] = i+1;}
        else {r[++rc] = i+1;}
    }
    ps[0] = 0;
    for (int i=0;i<n;i++) {
        char c; cin >> c;
        if (c=='1') {ps[i+1]++;}
        ps[i+1] += ps[i];
    }

    // lift, ps
    for (int i=0;i<n;i++) {
        lift_r[0][i+1] = upper_bound(l+1,l+n+1,r[i+1])-l-1;
        ps_r[0][i+1] = ps[lift_r[0][i+1]];

        lift_l[0][i+1] = lower_bound(r+1,r+n+1,l[i+1])-r;
        ps_l[0][i+1] = ps[lift_l[0][i+1]-1];
    }
    for (int d=1;d<l2;d++) {
        for (int i=0;i<n;i++) {
            lift_r[d][i+1] = lift_r[d-1][lift_r[d-1][i+1]];
            ps_r[d][i+1] = ps_r[d-1][lift_r[d-1][i+1]]+ps_r[d-1][i+1];

            lift_l[d][i+1] = lift_l[d-1][lift_l[d-1][i+1]];
            ps_l[d][i+1] = ps_l[d-1][lift_l[d-1][i+1]]+ps_l[d-1][i+1];
        }
    }

    for (int z=0;z<q;z++) {
        int a, b; cin >> a >> b;

        ll sum = 0, dist = 0;

        int cur = a;
        for (int d=l2-1;d>=0;d--) { // jump right
            if (lift_r[d][cur]<b) {
                dist |= (1<<d);
                sum += ps_r[d][cur];
                cur = lift_r[d][cur];
            }
        }
        dist++; // one more jump to reach b
        cur = b;
        for (int d=l2-1;d>=0;d--) { // jump left
            if (lift_l[d][cur]>a) {
                sum -= ps_l[d][cur];
                cur = lift_l[d][cur];
            }
        }
        sum += (ps[a]-ps[a-1])+(ps[b]-ps[b-1]); // if a and b are special

        cout << dist << ' ' << sum << '\n';
    }
}