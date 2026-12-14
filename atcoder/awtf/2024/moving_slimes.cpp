#include "bits/stdc++.h"
using namespace std;

long long a[250000];

int main() {
  int n, k; cin >> n >> k;
  for (int i=0;i<n;i++) {cin >> a[i];}
  long double ans = 0;
  long long sr = accumulate(a+n-k,a+n,0LL);
  long long sl = 0;
  for (int i=0;i<k-1;i++) {
    sl += a[i]; sr -= a[n-k+i];
    
    long double vl = (k-1 + (k-1-2*i))/2.0;
    long long com = sl+sr;
    ans = max(ans,((long double)com/k-(long double)sl/(i+1))/vl);
  }
  cout << fixed << setprecision(10) << ans;
}