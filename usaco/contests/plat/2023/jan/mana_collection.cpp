#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define pll pair<ll,ll>
#define f first
#define s second
#define chmin(a, b) a = min(a,b)
#define all(x) x.begin(),x.end()
#define vec vector

const ll INF = 1e18;
const int MAX_N = 18, MAX_Q = 2e5;

ll sp[MAX_N][MAX_N];

vec<pll> qry[MAX_N];
ll ans[MAX_Q] = {0};

ll dp[1<<MAX_N][MAX_N];
vec<pll> line[MAX_N];
ll rate[1<<MAX_N] = {0};

double isect(pll& a, pll& b) {return (double)(a.s-b.s)/(b.f-a.f);}

int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    
    int n, m; cin >> n >> m;

    for (int i=0;i<n;i++) {cin >> rate[(1<<i)];}
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) {
            sp[i][j] = INF;
        } sp[i][i] = 0;
    }
    for (int i=0;i<m;i++) {
        int a, b, t; cin >> a >> b >> t;
        --a; --b;
        sp[a][b] = t;
    }

    for (int k=0;k<n;k++) { // floyd-warshall
        for (int i=0;i<n;i++) {
            for (int j=0;j<n;j++) {
                chmin(sp[i][j],sp[i][k]+sp[k][j]);
            }
        }
    }
    for (int i=0;i<1<<n;i++) {
        for (int j=0;j<n;j++) {
            dp[i][j] = INF;
        }
    }
    for (int i=0;i<n;i++) { // base case
        dp[1<<i][i] = 0;
    }
    
    for (int mask=1;mask<(1<<n);mask++) {
        rate[mask] = rate[mask&(-mask)]+rate[mask^(mask&(-mask))]; // sum of rates

        for (int add=0;add<n;add++) {
            if ((1<<add)&mask) {
                for (int last=0;last<n;last++) {
                    if (last!=add && (1<<last)&mask && sp[last][add]!=INF) { // transition
                        chmin(dp[mask][add],dp[mask^(1<<add)][last]+rate[mask^(1<<add)]*sp[last][add]);
                    }
                }
            }
        }
    }

    for (int i=0;i<(1<<n);i++) { // -> lines
        for (int j=0;j<n;j++) {
            if (dp[i][j]!=INF) {
                line[j].pb({rate[i],-dp[i][j]});
            }
        }
    }
    int q; cin >> q;
    for (int i=0;i<q;i++) { // query process
        ll s1; int e; cin >> s1 >> e;
        qry[--e].pb({s1,i});
    }
    for (int i=0;i<n;i++) {
        sort(all(qry[i]));
        sort(all(line[i]));

        deque<int> dq;
        for (int j=0;j<line[i].size();j++) { // cht
            while (dq.size() && line[i][j].f==line[i][dq[0]].f) {
                dq.pop_front();
            }
            while (dq.size()>1 && isect(line[i][j],line[i][dq[0]])<=isect(line[i][dq[0]],line[i][dq[1]])) {
                dq.pop_front();
            } dq.push_front(j);
        }
        for (auto[s,id] : qry[i]) {
            while (dq.size()>1 && isect(line[i][dq.back()],line[i][dq[dq.size()-2]])<=s) {
                dq.pop_back();
            }

            ans[id] = s*line[i][dq.back()].f+line[i][dq.back()].s;
        }
    }
    
    for (int i=0;i<q;i++) {
        cout << ans[i] << '\n';
    }
}