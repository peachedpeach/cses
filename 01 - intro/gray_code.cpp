#include <bits/stdc++.h>

using namespace std;
#define ll long long

int main() {
    ll n; cin >> n;
    ll end = pow(2,n);
    
    // 0 1
    // 00 01 11 10
    // 000 001 011 010 110 111 101 100 
    // 0000 0001 0011 0010 0110 0111 0101 0100 1100 1101 1111 1110 1010 1011 1001 1000

    vector<string> dp; dp.push_back("");
    for (int i = 1; i <= n; i++) {
        vector<string> doop;
        for (int j = 0; j < dp.size(); j++) { // first half
            string curr = dp[j];
            doop.push_back("0" + curr);
        }
        for (int j = dp.size() - 1; j >= 0; j--) { // second half
            string curr = dp[j];
            doop.push_back("1" + curr);
        }
        dp = doop;
    }

    for (int i = 0; i < dp.size(); i++) {
        cout << dp[i] << "\n";
    }

    return 0;
}