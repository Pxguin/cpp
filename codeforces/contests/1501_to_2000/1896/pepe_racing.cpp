#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second

int dbg = 0;
int a[400];
int q = 0;
int n;

int test(vector<int>& b) {
    int ret = b[0];
    for (int x : b) {if (a[x]>a[ret]) {ret = x;}}
    return ret;
}

int qry(vector<int>& b) {
    q++;
    
    if (q>2*n*n-2*n+1) {
        std::string s2 = "!";
        cout<<s2<<endl;
        return 0;
    }
    
    std::string s = "?";
    for (int x : b) {
        s += " "+to_string(x+1);
    }
    cout << s << endl;
    if (dbg) {return test(b);}
    int x; cin >> x; return x-1;
}

void solve() {
    q = 0;
    
    cin >> n;
    if (dbg==1) {
        for (int i=0;i<n*n;i++) {a[i] = i;}
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        shuffle(a,a+n*n, std::default_random_engine(seed));
        for (int i=0;i<n*n;i++) {cout << a[i]<<' ';}cout<<'\n';
    }
    if (dbg==2) {
        for (int i=0;i<n*n;i++) {cin >> a[i];}
    };

    vector<vector<int>> grp(n);
    
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) {grp[i].push_back(i*n+j);}
    }

    vector<int> query;

    auto fix = [&](int i) {
        if (grp[i].size()==1) {return;}
        if (grp[i].empty()) {
            for (int j=0;j<n;j++) {
                if (grp[j].size()>1) {
                    grp[i].push_back(grp[j][0]);
                    grp[j].erase(grp[j].begin());
                    return;
                }
            }
        }
        if (grp[i].empty()) {return;}

        query.clear();
        for (int x : grp[i]) {
            query.push_back(x);
        }
        for (int j=0;j<n;j++) {
            if (j!=i) {
                for (int x : grp[j]) {
                    if (query.size()==n) {break;}
                    if (x!=grp[j].back() || grp[j].size()==1) {
                        query.push_back(x);
                    } 
                }
            }
        }
        int res = qry(query);
        for (int j=0;j<n;j++) {
            for (int k=0;k<grp[j].size();k++) {
                int& x = grp[j][k];
                if (x==res) {
                    swap(grp[i].back(),x);
                    return;
                }
            }
        }
    };

    for (int i=0;i<n;i++) {
        fix(i);
    }
    vector<int> ans;
    while (ans.size()!=n*n-n+1) {
        query.clear();
        for (int i=0;i<n;i++) {
            query.push_back(grp[i].back());
        }
        int res = qry(query);
        ans.push_back(res);
    
        for (int i=0;i<n;i++) {
            if (grp[i].back()==res) {
                grp[i].pop_back();
                fix(i);
                break;
            }
        }
    }
    std::string s = "!";
    for (int x : ans) {
        s += " "+to_string(x+1);
    }
    cout << s << endl;
    
    if (dbg) {
        for (int i=0;i<ans.size();i++) {
            assert(a[ans[i]]==n*n-i-1);
        }
    }
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
