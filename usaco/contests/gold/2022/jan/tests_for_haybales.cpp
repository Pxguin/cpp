#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAX_N = 1e5+1;
vector<int> adj[MAX_N];
ll k;
ll a[MAX_N];

ll dfs(int cur) {
    ll ret = (adj[cur].size()>0);
    for (int i=adj[cur].size()-1;i>=0;i--) {
        if (i==adj[cur].size()-1) {
            a[adj[cur][i]] = a[cur]-k-1;
        }
        ll res = dfs(adj[cur][i]);
        ret += res;
        if (i!=0) {
            a[adj[cur][i-1]] = a[adj[cur][i]]-res;
        }
    }
    assert(ret>=0&&ret<=k);
    return ret;
}

int main() {
    ll n; cin >> n;

    vector<ll> dep(n+1,-1);
    for (int i=0;i<n;i++) {
        int j; cin >> j;
        dep[i] = j;
        adj[j].push_back(i);
    }
    k = n+1;
    a[n] = 0;
    dfs(n);

    ll d = a[0];
    cout<<k<<'\n';
    for (int i=0;i<n;i++) {
        cout<<a[i]-d<<'\n';

        assert(a[i]-d<=1e18);
        if (i) {assert(a[i]>=a[i-1]);}
        assert(a[dep[i]-1]-a[i] <= k);
    }
}