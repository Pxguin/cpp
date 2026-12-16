#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll _tm = 59, tp = 31;

ll resp(string s) {
    ll zzz = 1;
    ll ret = 0;
    for (auto x : s) {
        ret += (x-'a'+1) % _tm * zzz % _tm;
        ret %= _tm;
        zzz = zzz*tp%_tm;
    }
    return ret;
}
static const bool local = false;
ll qry(string s) {
    cout << "? " << s << endl;
    if (local) {return resp(s);}
    ll a; cin >> a; return a;
}

void solve() {
    if (local) {cin >> tp >> _tm;}

    ll p = qry("aa");
    p--;

    string qry3 = "zzzzzzzzz";
    ll q2 = qry(qry3);
    
    ll tmp = q2;
    ll mn = -max(p+1,q2);

    for (int b=qry3.length()-1;b>=0;b--) {
        if (tmp<0) {break;}
        ll exp = pow(p,b);
        ll delta = min(25LL,(tmp-mn)/exp);
        tmp -= exp*delta;
        assert(delta>=0);
        qry3[b] = (char)(qry3[b]-delta);
    }
    assert(tmp<0);
    ll m = qry(qry3)-tmp;
    cout << "! " << p << ' ' << m << endl;
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
