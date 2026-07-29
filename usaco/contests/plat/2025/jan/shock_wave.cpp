#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define chmin(a, b) a = min(a,b)
#define chmax(a, b) a = max(a,b)

const int MAX_N = 1e5;
ll p[MAX_N], e[MAX_N+1];
ll n;

bool check(ll k) {
    ll mn = 0, mx = k;
    for (int i=0;i<n;i++) {
        ll num = p[i]-k*(ll)i;
        ll den = (n-1)-2*i;
        
        if (den<0) {
            if (num>0) {mx = -1;}
            chmin(mx,num/den);
        } else if (den>0) {
            if (num>0) {
                chmax(mn,(num+den-1)/den);
            }
        }
    }
    if (n&1) {
        if (n/2*k<p[n/2]) {return false;}
    }
    
    if (mn<=mx) {return true;}

    ll b = max(0LL,mn-1);
    if (k-1-b<0) {return false;}

    for (int i=0;i<n+1;i++) {e[i] = 0;}
    for (int i=0;i<n;i++) {
        ll rem = p[i]-b*(n-1-i)-(k-1-b)*i;
        if (rem>0) {
            e[max(0LL,i-rem+1)]++;
            e[min((ll)n,i+rem)]--;
        }
    }
    int cnt = 0;
    for (int i=0;i<n;i++) {
        cnt += e[i];
        if (cnt==0) {return true;}
    } return false;
}

void solve() {
    cin >> n;
    for (int i=0;i<n;i++) {cin >> p[i];}

    ll lo = 0, hi = 0;
    for (int i=0;i<n;i++) {hi = max(hi,2*((p[i]+(n-2))/(n-1)));}
    ll mid = (lo+hi)/2, ans = 0;
    
    while (lo<=hi) {
        if (check(mid)) {
            ans = mid;
            hi = mid-1;
        } else {
            lo = mid+1;
        }
        mid = (lo+hi)/2;
    }
    cout << ans << '\n';
}

int main() {
	ios::sync_with_stdio(false); cin.tie(0);
    
    int t; cin >> t;
    while (t--) {solve();}
}