#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    ll k, x; cin >> k >> x;
    ll a = (1LL<<k);
    
    vector<bool> ops;
    while (x!=a) {
        if (x<a) {x *= 2; ops.push_back(false);}
        else {x -= (2*a-x); ops.push_back(true);}
    }
    cout << ops.size() << '\n';
    for (int i=ops.size()-1;i>=0;i--) {cout << (ops[i] ? 2 : 1) << ' ';}
    cout << '\n';
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
