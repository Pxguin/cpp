#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second

using P = pair<ll,ll>;
P operator-(const P &l, const P &r) { return P(l.f - r.f, l.s - r.s); }
P operator+(const P &l, const P &r) { return P(l.f + r.f, l.s + r.s); }

ll sq(ll a) { return a * a; }                       // square
ll norm(const P &p) { return sq(p.f) + sq(p.s); }  // x^2 + y^2
ll cross(const P &a, const P &b) { return a.f * b.s - a.s * b.f; }  // cross product
ll cross(const P &p, const P &a, const P &b) {                      // cross product
	return cross(a - p, b - p);
}

vector<int> hullInd(const vector<P> &v) {
	int ind = int(min_element(v.begin(),v.end()) - begin(v));
	vector<int> cand, hull{ind};
	for (int i=0;i<v.size();i++) if (v[i] != v[ind]) cand.push_back(i);

	sort(cand.begin(),cand.end(), [&](int a, int b) {  // sort by angle, tiebreak by distance
		P x = v[a] - v[ind], y = v[b] - v[ind];
		ll t = cross(x, y);
		return t != 0 ? t > 0 : norm(x) < norm(y);
	});

	for (auto& c : cand) {
		while (hull.size() > 1 && cross(v[end(hull)[-2]], v[hull.back()], v[c]) <= 0) {
			hull.pop_back();  // pop until counterclockwise and size > 1
		}
		hull.push_back(c);
	}

	return hull;
}

inline bool up(P p) {
    return p.s > 0 or (p.s == 0 and p.f >= 0);
}

int main() {
    int n; cin >> n;
    vector<vector<P>> vec(n); 
    for (int i=0;i<n;i++) {
        int g; cin >> g;
        while (g--) {
            int a, b; cin >> a >> b;
            vec[i].push_back({a,b});
        }
    }
    vector<P> pts;
    for (int i=0;i<n;i++) {
        vector<int> hull = hullInd(vec[i]);
        vector<P> aaaa;
        for (int x : hull) {aaaa.push_back(vec[i][x]);}
        vec[i] = aaaa;
        for (int j=0;j<hull.size();j++) {pts.push_back({i,j});}
    }

    sort(pts.begin(), pts.end(), [&] (P a2, P b2) {
        P a = vec[a2.f][a2.s], b = vec[b2.f][b2.s];
        a = vec[a2.f][(a2.s+1)%vec[a2.f].size()]-a;
        b = vec[b2.f][(b2.s+1)%vec[b2.f].size()]-b;
        return up(a) == up(b) ? a.f * b.s > a.s * b.f : up(a) < up(b);
    });

    vector<int> prev(n,-1);
    P sum = {0,0};
    ll ans = 0;
    bool flag = false;
    for (int i=0;i<2*pts.size();i++) {
        auto[g,j] = pts[i%pts.size()];
        if (prev[g]!=-1) {
            flag = true;
            sum = sum-vec[g][prev[g]];
        }
        
        sum = sum+vec[g][prev[g]=(j+1)%vec[g].size()];
        if (flag) {
            ans = max(ans,norm(sum));
        }
    }
    cout << ans << '\n';
}