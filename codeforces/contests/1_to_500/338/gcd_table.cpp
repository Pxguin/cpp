#include <bits/stdc++.h>
using namespace std;

#define ll long long

namespace CRT {
    ll normalize(ll a, ll b) {return (a%b+b)%b;}

    ll gcdex(ll a, ll b, ll& x, ll& y) {
        x = 1, y = 0;
        ll x1 = 0, y1 = 1, a1 = a, b1 = b;
        while (b1) {
            ll q = a1 / b1;
            tie(x, x1) = make_tuple(x1, x - q * x1);
            tie(y, y1) = make_tuple(y1, y - q * y1);
            tie(a1, b1) = make_tuple(b1, a1 - q * b1);
        }
        return a;
    }

    struct Eq {
        ll a, m;
        Eq(ll a, ll m) : a(a), m(m) {}
    };

    static vector<Eq> C;
    static inline ll mx = 1e13;

    ll safemul(ll a, ll b) {
        if (b && mx/abs(b)<abs(a)) {return -mx;}
        return a*b;
    }

    static ll Solve() {
        int k = C.size();

        ll ans = C[0].a, mod = C[0].m;
        for (int i=1;i<k;i++) {
            ll x, y;
            ll g = gcd(mod,C[i].m);
            gcdex(mod/g,C[i].m/g,x,y);
            if ((ans-C[i].a)%g) {return -mx;}
            
            ll k = (C[i].a-ans)/g % (C[i].m/g) * x % (C[i].m/g);
            k = normalize(k, (C[i].m/g));
            
            ll a2 = safemul(k,mod);
            if (a2==-mx) {return -mx;}
            ans = ans+a2;
            if (ans>mx) {return -mx;}

            mod /= g;
            ll e = safemul(mod,C[i].m);
            if (e==-mx) {return ans;}
            mod = e;
        }
        return ans;
    }
}

int main() {
    ll n, m, k; cin >> n >> m >> k;
    
    vector<ll> a(k);
    for (int i=0;i<k;i++) {cin >> a[i];}

    for (ll i=0;i<k;i++) {
        CRT::C.push_back(CRT::Eq((i+1)%a[k-i-1],a[k-i-1]));
    }
    ll i = 1;
    for (int l=0;l<k;l++) {
        ll z = a[l];
        ll g = gcd(i,z);
        i /= g;
        if (CRT::mx/z<i) {cout<<"NO"; return 0;}
        i *= z;
    }
    
    ll j = CRT::Solve();
    
    if (j<=k && j>=0) {j += ((k-j)/i+1)*i;}
    j-=k;
    //cout<<i<<' '<<j<<'\n';

    if (!(i>0 && i<=n && j>0 && j<=m-k+1)) {cout << "NO";}
    else {
        for (ll x=j;x<j+k;x++) {
            if (gcd(i,x)!=a[x-j]) {cout<<"NO"; return 0;}
        }
        cout << "YES";
    }
}