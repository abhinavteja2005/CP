#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e9;

// required complexity: O(N^2*Vmax) 

int main(){
    int N;
    int W;
    cin >> N >> W;
    vector <int> w(N);
    vector <int> v(N);
    
    int V = 0;
    for(int i = 0; i < N; i++){
        cin >> w[i] >> v[i];
        
    }
    for(int i = 0; i < N; i++){
        V += v[i];
    }
    
    // let us design a  1D DP array which gives the minimum weight for the given value V
    vector<int> a(V + 1, MAX); // fill all with MAX
    a[0] = 0; // you dont need any weight for this

    // we are trying to minimise the required weight for a given value v
    // an object i has value v[i] and weight w[i], so we can obtain cost j with the help of adding object i to knapsack with total value  j - v[i]
    // we chose the min
    for(int i = 0; i < N; i++){ // N turns
        for(int j = V; j >= v[i]; j--){ //V turns, which is N*Vavg can be estimated as N*Vmax
            a[j] = min(a[j], a[j - v[i]] + w[i]); 
        }
    } // overall complexity: N^2.Vmax

    // now find the cost corresponding to required W
    int j;
    for(j = V; j >= 0; j--){
        if(a[j] <= W){
            break;
        }
    }
    cout << j << endl;

    return 0;
}