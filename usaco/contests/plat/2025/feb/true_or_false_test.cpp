#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct Node {
    ll sum = 0;
    int l = 0, r = 0, cnt = 0;
} segtree[5000000];

int ctr = 0;
int M;
vector<ll> vals;
vector<int> root;

int upd(int prev, int l, int r, int pos, ll val) {
    int cur = ++ctr;
    segtree[cur] = segtree[prev];
    segtree[cur].cnt++;
    segtree[cur].sum += val;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) segtree[cur].l = upd(segtree[prev].l, l, mid, pos, val);
    else segtree[cur].r = upd(segtree[prev].r, mid + 1, r, pos, val);
    return cur;
}

ll query(int cur, int k, int l, int r) {
    if (k <= 0 || !cur) return 0;
    if (l == r) return (segtree[cur].sum / segtree[cur].cnt) * k;
    int mid = (l + r) >> 1;
    int lc = segtree[segtree[cur].l].cnt;
    if (k <= lc) return query(segtree[cur].l, k, l, mid);
    return segtree[segtree[cur].l].sum + query(segtree[cur].r, k - lc, mid + 1, r);
}

void init(const vector<pair<ll,ll>>& ab, int N) {
    for (auto&[a,b] : ab) {vals.push_back(b);}
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    M = vals.size();
    root.assign(N + 1, 0);
}

void insert(int idx, ll val) {
    int pos = lower_bound(vals.begin(), vals.end(), val) - vals.begin() + 1;
    root[idx] = upd(root[idx - 1], 1, M, pos, val);
}

ll sum(int idx, int k) {
    return query(root[idx+1], k, 1, M);
}

int main() {
    int n, q; cin >> n >> q;
    vector<pair<ll,ll>> ab(n);
    for (int i=0;i<n;i++) {
        cin >> ab[i].first >> ab[i].second;
    }
    sort(ab.begin(),ab.end(),[&](const auto& a, const auto& b) {return a.first+a.second>b.first+b.second;});

    // segtree init
    init(ab,n);
    for (int i=0;i<n;i++) {insert(i+1,ab[i].second);}

    vector<ll> ans(n+1,0);
    for (int i=0;i<n;i++) {
        ans[0] += ab[i].first;
    }

    vector<ll> ss(n+1,0);
    for (int i=n-1;i>=0;i--) {ss[i] = ss[i+1]+ab[i].first;}

    set<int> dp;
    set<pair<int,int>> todo;
    vector<ll> cache(n);
    
    // min k f(j,k)>=f(i,k)
    auto cmp = [&](int i, int j)->ll {
        int l=0,h=n,mid=(l+h)/2;
        ll ans = 12856789122;
        while (l<=h) {
            bool check = ss[j+1]-sum(j,mid) >= ss[i+1]-sum(i,mid);
            
            if (check) {h = mid-1; ans = mid;}
            else {l = mid+1;}
            mid = (l+h)/2;
        }
        
        return cache[i]=ans;
    };

    for (int i=0;i<n;i++) {dp.insert(i);}
    for (auto it=dp.begin();next(it)!=dp.end();it++) {
        todo.insert({cmp(*it,*next(it)),*it});
    }

    for (int i=1;i<=n;i++) {
        if (*dp.begin()==i-2) {
            dp.erase(dp.begin());
        }
        while (todo.size() && todo.begin()->first<=i) {
            auto[t,j] = *todo.begin(); todo.erase(todo.begin());
            if (!(dp.find(j)!=dp.end() && cache[j]==t)) {continue;}
            auto it = dp.erase(dp.find(j));

            if (it!=dp.begin()) {
                todo.erase(make_pair(cache[*prev(it)],*prev(it)));
                todo.insert({cmp(*prev(it),*it),*prev(it)});
            }
            if (it!=dp.end() && next(it)!=dp.end()) {
                todo.insert({cmp(*it,*next(it)),*it});
            }
        }
        ans[i] = ss[*dp.begin()+1]-sum(*dp.begin(),i);
    }
    while (q--) {
        int x; cin >> x;
        cout << ans[x] << '\n';
    }
}
