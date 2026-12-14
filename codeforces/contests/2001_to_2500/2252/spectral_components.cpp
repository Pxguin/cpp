#include <bits/stdc++.h>
using namespace std;


const int MAX_N = 2e5;
int c[MAX_N], k[MAX_N];
vector<int> adj[MAX_N];
stack<int> stk[MAX_N];
unordered_map<int,vector<int>> cadj[MAX_N];
int dep[MAX_N], last[MAX_N];
long long ans[MAX_N];

struct DSU {
    int n;
    
    vector<int> lnk, sz, mn;
    DSU(int n) {
        this->n = n;
        this->lnk = vector<int>(static_cast<size_t>(n));
        this->mn = vector<int>(static_cast<size_t>(n));
        for (int i=0;i<n;i++) {
            this->lnk[i] = i;
            this->mn[i] = i;
        }
        this->sz = vector<int>(n,1);
    }
    int get(int x) {return lnk[x]==x ? x : lnk[x]=get(lnk[x]);}

    void cmb(int a2, int b2) {
        auto a = static_cast<size_t>(get(a2)), b = static_cast<size_t>(get(b2));
        if (sz[a]<sz[b]) {swap(a,b);}
        sz[a] += sz[b];
        lnk[b] = static_cast<int>(a);
        mn[a] = dep[mn[a]]<dep[mn[b]] ? mn[a] : mn[b];
    }
    ~DSU() = default;
};

DSU dsu(0);

void dfs(int cur,int par=-1, int d=0) {
    dep[cur] = d;

    int v = -1;
    if (last[c[cur]]!=-1) {
        v = last[c[cur]];
    }
    last[c[cur]] = cur;

    for (int x : adj[cur]) {
        if (x==par) {continue;}
        dfs(x,cur,d+1);
        dsu.cmb(x,cur);
    }
    if (v!=-1) {
        cadj[dsu.mn[dsu.get(v)]][-1].push_back(c[cur]); // temp array
    }
    cadj[cur][-1].push_back(c[cur]);
}

void dfs2(int cur, int par=-1) {
    vector<int> trogolyadyte = cadj[cur][-1];
    cadj[cur][-1].clear();
    for (auto x : trogolyadyte) {
        if (stk[x].size() && stk[x].top()!=cur) {
            cadj[stk[x].top()][x].push_back(cur);
            cadj[cur][x].push_back(stk[x].top());
        }
        if (!stk[x].size() || stk[x].top()!=cur) {
            stk[x].push(cur);
        }
    }
    for (int x : adj[cur]) {
        if (x==par) {continue;}
        dfs2(x,cur);
    }
    for (auto x : trogolyadyte) {
        if (stk[x].size() && stk[x].top()==cur) {stk[x].pop();}
    }
}

int sz[MAX_N];
// Subset trees all constructed, now calculating centroids
void dfs3(int cur, int par=-1, int rt=-1) {
    sz[cur] = (c[cur]==c[rt]);
    for (auto x : cadj[cur][c[rt]]) {
        if (x==par) {continue;}
        dfs3(x,cur,rt);
        sz[cur] += sz[x];
    }
}
int dfs4(int cur, int par=-1, int rt=-1) {
    for (auto x : cadj[cur][c[rt]]) {
        if (x==par) {continue;}
		if (sz[x]*2 > sz[rt]) { return dfs4(x,cur,rt); }
	}
	return cur;
}
long long dfs5(int cur, int par=-1, int rt=-1) { // recalculate size and distance
    sz[cur] = (c[cur]==c[rt]);
    long long ret = 0;
    for (auto x : cadj[cur][c[rt]]) {
        if (x==par) {continue;}
        long long w = abs(dep[x]-dep[cur]);
        ret += dfs5(x,cur,rt)+w*sz[x];
        sz[cur] += sz[x];
    }
    return ret;
}
void dfs6(int rt, long long in, int col) { // answer
    priority_queue<pair<long long,pair<int,int>>> pq;
    int rem = k[col]-1;
    ans[col] = in;
    pq.push({0,{0,rt}});
    //cout << rt << ' ' << col << ' ' << ans[col]<<'\n';
    while (rem>0) {
        auto[w,p] = pq.top(); pq.pop();
        auto[x,cur] = p;
        //cout << w << ' ' << x << ' ' << cur << '\n';
        int ok = min(x,rem);
        rem -= ok; ans[col] -= w*ok;
        x -= ok;
        sz[cur] = -1;
        if (x==0) {
            for (int to : cadj[cur][col]) {
                if (sz[to]!=-1) {
                    int amt = abs(dep[to]-dep[cur]);
                    pq.push({sz[to],{amt,to}});
                }
            } 
        }
    }
}

void solve() {
    int n; cin >> n;

    for (int i=0;i<n;i++) {
        cin >> c[i];
        c[i]--;
    }
    for (int i=0;i<n;i++) {
        cin >> k[i];
        adj[i].clear();
        cadj[i].clear();
    }
    dsu = DSU(n);
    // 
    for (int i=0;i<n-1;i++) {
        int a, b; cin >> a >> b;
        adj[--a].push_back(--b);
        adj[b].push_back(a);
    }
    fill(last,last+n,-1);
    dfs(0);
    fill(last,last+n,-1);
    dfs2(0);
    /*for (int i=0;i<n;i++) {
        cout << "HI " << i << '\n';
        for (int j=0;j<n;j++) {
            if (cadj[j].contains(i)) {
                for (auto[a,b] : cadj[j][i]) {
                    cout << j << ' ' << "{"<<a<<", "<<b<<"}\n";
                }
            }
        }
    }*/
    //cout<<endl;return;
    fill(sz,sz+n,0);
    fill(last,last+n,-1);
    fill(ans,ans+n,-1);
    for (int i=0;i<n;i++) {
        if (last[c[i]]==-1) {
            dfs3(i,-1,i);
            last[c[i]] = dfs4(i,-1,i);
            //cout << c[i] << ' '<<last[c[i]] << ' ' << sz[i]<<'\n';
            //cout << dfs5(last[c[i]],-1,i) << '\n';
            dfs6(last[c[i]],dfs5(last[c[i]],-1,i),c[i]);
            
        }
    }
    for (int i=0;i<n;i++) {
        cout << ans[i] << ' ';
    } cout << '\n';
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
