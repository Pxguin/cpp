#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    ll a, b; cin >> a >> b;
    if (a%2 != b%2) {
        if (b%2) {
            cout << -1 << '\n';
            return;
        } else {
            b /= 2;
            a *= 2;
            if (a%2!=b%2) {
                cout << -1 << '\n';
                return;
            }
        }
    }
    if (a%2==1) {
        cout << a*b+1 << '\n';
        return;
    }
    cout << max(a+b,a*(b/2)+2) << '\n';
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
