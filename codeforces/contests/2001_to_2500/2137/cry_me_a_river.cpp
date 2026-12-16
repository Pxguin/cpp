#include <bits/stdc++.h>
using namespace std;

#define ll long long

vector<vector<int>> radj;
vector<vector<bool>> dp;
vector<int> topo;
vector<int> cnt;

struct FEFEDF {
bool operator()(const auto& a, const auto& b) {return topo[a.first]<topo[b.first];}

};

void update(int s, bool wod=false) {
    priority_queue<pair<int,bool>,vector<pair<int,bool>>,FEFEDF> pq;
    pq.push({s,wod});
    unordered_set<int> vis;
    while (pq.size()) {
        auto[cur,upd] = pq.top(); pq.pop();
        int hsh = (cur+1)*(upd?-1:1);
        if (vis.contains(hsh)) {continue;}
        vis.insert(hsh);
        for (int x : radj[cur]) {
            if (dp[cur][1] && upd) {
                if (--cnt[x]==0) {
                    dp[x][0] = 0;
                    pq.push({x,false});
                }
            }
            if (!dp[cur][0]) {
                if (!dp[x][1]) {
                    dp[x][1] = 1;
                    pq.push({x,true});
                }
            }
        }
    }
}

void upd(int cur) {
    if (!dp[cur][1] || dp[cur][0]) {
        bool a = dp[cur][1];
        dp[cur][1] = true;
        dp[cur][0] = false;
        update(cur,!a);
    }
    for (int x : radj[cur]) {
        if (!dp[x][1]) {
            dp[x][1] = true;
            update(x,true);
        }
    }
}

vector<int> ind;

void solve() {
    int n, m, q; cin >> n >> m >> q;
    radj.clear();
    radj = vector<vector<int>>(n);
    auto adj = vector<vector<int>>(n);
    dp = vector<vector<bool>>(n,{true,false});
    cnt = vector<int>(n,0);
    ind = vector<int>(n,0);

    for (int i=0;i<m;i++) {
        int a, b; cin >> a >> b;
        radj[--b].push_back(--a);
        adj[a].push_back(b);
    }

    topo = vector<int>(n);
    int sz = 0;
    queue<int> qe; 
    for (int i=0;i<n;i++) {
        if ((ind[i]=radj[i].size())==0) {
            qe.push(i);
        }
        cnt[i] = adj[i].size();
    }
    while (qe.size()) {
        topo[qe.front()] = sz++;
        for (int x : adj[qe.front()]) {
            if (--ind[x]==0) {qe.push(x);}
        }
        qe.pop();
    }
    
    while (q--) {
        int x, u; cin >> x >> u;
        if (x==1) {
            upd(--u);
        } else {
            cout << (dp[--u][0] ? "YES" : "NO") << '\n';
        }
    }
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
