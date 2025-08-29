#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n,m;
    ll a,b;
    cin >> n >> m;
    vector<vector<ll>> s(n);
    for(int i=0;i<m;i++)  {
        cin >> a >> b;
        s[a-1].push_back(b-1);
        s[b-1].push_back(a-1);
    }
    ll k,p=0,q;
    ll count=1;
    if(m!=n)  {
        cout << "No\n";
        return 0;
    }
    else  {
        for(int i=0;i<n;i++)  {
            if(s[i].size()!=2)  {
                cout << "No\n";
                return 0;
            }
        }
        q=0;
        p=s[0][0];
        while(p!=0)  {
            if(count > n)  {
                cout << "No\n";
                return 0;
            }
            count++;
            for(int i=0;i<2;i++)  {
                if(s[p][i]==q)  {
                    continue;
                }
                    q=p;
                    p=s[p][i];
                    break;
            }
        }
        if(count == n){
            cout << "Yes\n";
        }else{
            cout << "No\n";
        }
        
    }
    return 0;
}