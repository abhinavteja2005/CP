/*
I came across a question,
Find number of substrings of a binary string with more number of 1s than 0s
*/

#include <bits/stdc++.h>
using namespace std;


long long merge_and_count(vector<int>& a, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);

    long long count = 0;
    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (left[i] < right[j]) {
            // left[i] < right[j] => count valid pairs
            count += n2 - j;  // All remaining right[] > left[i]
            i++;
        } else {
            j++;
        }
    }

    // Now merge the sorted arrays
    i = 0, j = 0;
    while (i < n1 && j < n2) {
        if (left[i] <= right[j]) {
            a[l++] = left[i++];
        } else {
            a[l++] = right[j++];
        }
    }
    while (i < n1) a[l++] = left[i++];
    while (j < n2) a[l++] = right[j++];

    return count;
}

long long count_pairs(vector<int>& a, int l, int r) {
    if (l >= r) return 0;
    int m = (l + r) / 2;
    long long count = 0;
    count += count_pairs(a, l, m);
    count += count_pairs(a, m + 1, r);
    count += merge_and_count(a, l, m, r);
    return count;
}

int main() {
    string s;
    cin >> s;
    int sum = 0;
    int count = 0;
    multiset<int> m; // to count number of j's less than is such that sum[i] - sum[j - 1] > 0
    // this takes O(n^2)
    m.insert(0);
    for(int i = 0; i < s.size(); i++){
        if(s[i] == '1'){
            sum += 1;
        }else{
            sum -= 1;
        }
        count += distance(m.begin(), m.lower_bound(sum));
        m.insert(sum);
    }
    cout << count << endl;



    sum = 0;
    vector<int> a(s.size());
    for (int i = 0; i < s.size(); i++) {
        sum += (s[i] == '1') ? 1 : -1;
        a[i] = sum;
    }

    // Add base case prefix sum 0 at beginning
    a.insert(a.begin(), 0);

    cout << count_pairs(a, 0, a.size() - 1) << endl;
    return 0;
}


