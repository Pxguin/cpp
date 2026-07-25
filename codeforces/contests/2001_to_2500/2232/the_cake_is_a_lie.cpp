#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define chmin(a, b) a = min(a,b)

ll gcd(ll a, ll b, ll& x, ll& y) {
    if (b==0) {
        x = 1; y = 0;
        return a;
    }
    ll x1, y1;
    ll g = gcd(b,a%b,x1,y1);
    x = y1;
    y = x1-y1*(a/b);
    return g;
}

void solve() {
    ll n, a, b, k; cin >> n >> a >> b >> k;

    ll x, y;
    ll g = gcd(a,b,x,y);

    ll ans = n; // min amount lost
    ll first_chain = 0, chain = 0;

    if (a==b && k%a==0) { // side case (infinite)
        cout << n << '\n';
        return;
    }
    if (k%a==0) {first_chain = 1;} // side case

    if (k%g==0) { // solution to equation exists?
        a /= g; b /= g; k /= g;
        g = gcd(a,b,x,y);
        x *= k; y *= k;

        if (k%(a+b)==0) { // side case
            chain = n-1;
        } else {
            if (k%a == 0) { // find first chain
                ll x1 = k/a;
                while ((k-(x1*b))%a == 0) {
                    ll x2 = (k-(x1*b))/a;
                    if (x2>=0) {
                        first_chain++;
                        x1 = x2;
                    } else {break;}
                }
            }
            if (a>b) {
                swap(a,b);
                swap(x,y);
            }
            // solve c bounds
            ll c_mn = (x>0 ? -x/b : (-x+b-1)/b); // bounded by x
            ll c_mx = (y>0 ? y/a : (y-a+1)/a); // bounded by y

            if (c_mn<=c_mx) {
                for (ll p=1,exp=0;p<=k;p*=b,exp++) { // p = b^n
                    ll inv, y1;
                    gcd((a+b)%p, p, inv,y1); // inverse of a+b mod b^n
                    ll c = ((y-x)%p * inv %p+p)%p;

                    ll c_l = (c_mn%p+p)%p, c_r = (c_mx%p+p)%p;
                    if (c_r<c_l) {c_r += p;} // solve for c
                    if (c<c_l) {c += p;}

                    if ((c_l<=c && c<=c_r) || (c_mx-c_mn)>=p) { // make sure it can go in [c_mn,c_mx]
                        chain = exp+1;                
                    }
                }
            }
        }
    }
    chain++; // blah blah blah math...
    if (first_chain>=n) {
        ans = 0;
    } else {
        chmin(ans,(n-first_chain+chain-1)/chain);
    }
    chmin(ans,(n+chain-1)/chain);

    cout << n-ans << '\n';
}
 
int main() {
	ios::sync_with_stdio(false); cin.tie(0);

    int t; cin >> t;
    while (t--) {solve();}
}