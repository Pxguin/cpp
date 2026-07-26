#include <bits/stdc++.h>
using namespace std;

#define vec vector

int main() {
	ios::sync_with_stdio(false); cin.tie(0);
    freopen("milkorder.in","r",stdin);
    freopen("milkorder.out","w",stdout);

    int n, m, k; cin >> n >> m >> k;
    vec<int> h(m);
    vec<int> ord(n,-1);
    vec<int> used(n+1,-1);
    int state = 0;
    for (int i=0;i<m;i++) {
        cin >> h[i];
        if (h[i]==1) {state = 1;}
    }
    for (int i=0;i<k;i++) {
        int c, p; cin >> c >> p;
        ord[--p] = c;
        used[c] = p;
        if (c==1) {state = 2;}
    }

    int pos = 0;
    if (state==1) {
        for (int i=0;i<m;i++) {
            if (used[h[i]]!=-1) {pos = used[h[i]];}
            else {
                while (ord[pos]!=-1) {pos++;}
                ord[pos] = h[i];
                used[h[i]] = pos;
            }
        }
    } else if (state==0) {
        pos = n-1;
        for (int i=m-1;i>=0;i--) {
            if (used[h[i]]!=-1) {pos = used[h[i]];}
            else {
                while (ord[pos]!=-1) {pos--;}
                ord[pos] = h[i];
            }
        }
        for (int i=0;i<n;i++) {
            if (ord[i]==-1) {used[1] = i; break;}
        }
    }
    cout << used[1]+1 << '\n';
}