#include <bits/stdc++.h>
using namespace std;

#define ll long long

void solve() {
    string s; cin >> s;
    int col = 0, row = 0;
    if (s[0]=='R' && s[1]>='0'&&s[1]<='9') {
        for (int i=2;i<s.size();i++) {
            if (s[i]=='C') {
                col = stoi(s.substr(i+1,s.size()-i-1));
                row = stoi(s.substr(1,i-1));
                string cc = "";
                bool flag = false;
                for (int i=5;i>=0;i--) {
                    int p = 0;
                    for (int j=0;j<=i;j++) {
                        p += pow(26,j);
                    }
                    if (p<=col || flag) {
                        flag = true;
                        int p2 = (col-p)/pow(26,i) + 1;
                        if (p2!=0) {
                            cc += (char)(p2+'A'-1);
                            col -= p2*pow(26,i);
                        }
                    }
                }
                cout << cc<<row<<'\n';
                return;
            }
        }
    }
    for (int i=0;i<s.size();i++) {
        if (s[i]>='0'&&s[i]<='9') {
            for (int j=i-1,p=1;j>=0;j--,p*=26) {
                col += (s[j]-'A'+1)*p;
            }
            row = stoi(s.substr(i,s.size()-i));
            cout << "R"<<row<<"C"<<col<<'\n';
            return;
        }
    }
}

int main() {
	int t; cin >> t;
    while (t--) {solve();}
}
