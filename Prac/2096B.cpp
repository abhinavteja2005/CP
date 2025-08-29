#include <bits/stdc++.h>
using namespace std;

bool compare(int a, int b){
    return a > b;
}

int main() {
    int t;
    cin >> t;
    while(t--){
        int n, k;
        cin >> n >> k;
        vector<long long> l(n);
        vector<long long> r(n);
        for(int i = 0; i < n; i++){
            cin >> l[i];
        }
        for(int i = 0; i < n; i++){
            cin >> r[i];
        }
        long long sum = 0;
        vector<long long> a(n);
        for(int i = 0; i < n; i++){
            if(l[i] > r[i]){
                sum += l[i];
                a[i] = r[i];
            }else{
                sum += r[i];
                a[i] = l[i];
            }
        }
        sort(a.begin(), a.end(), compare);
        for(int i = 0; i < k - 1; i++){
            sum += a[i];
        }
        cout << sum + 1 << endl;

    }
    return 0;
}
