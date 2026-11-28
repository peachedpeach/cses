#include <bits/stdc++.h>

using namespace std;
#define ll long long

ll modulo = 1e9 + 7;
ll m;

vector<ll> ways(ll c, ll s) {
    vector<ll> pascals_tiny_pecker(m+1, 0);
    pascals_tiny_pecker[s] = 1;
    if (s + 1 <= m) {
        pascals_tiny_pecker[s+1] = 1;
    }
    if (s - 1 >= 1) {
        pascals_tiny_pecker[s-1] = 1;
    }
    
    vector<ll> pascals_castration(m+1);
    for (int i = 1; i <= c; i++) {
        for (int e = 1; e <= m; e++) {
            ll sum = pascals_tiny_pecker[e];
            if (e + 1 <= m) {
                sum += pascals_tiny_pecker[e+1];
                sum %= modulo;
            }
            if (e - 1 >= 1) {
                sum += pascals_tiny_pecker[e-1];
                sum %= modulo;
            }
            pascals_castration[e] = sum;
        }
        pascals_tiny_pecker = pascals_castration;
    }

    return pascals_tiny_pecker;
}

int main() {
    ll n; cin >> n; cin >> m;
    vector<ll> arr(n);
    vector<pair<ll,ll>> zeros; // vector of tuple (start, end) index
    ll start = -1;
    ll prev = -1;
    bool started = false;
    for (int i = 0; i < n; i++) {
        ll input; cin >> input;
        arr[i] = input;
        if (input == 0 && not(started)) {
            start = i - 1;
            started = true;
        } else if (input == 0 && started) {
            continue;
        } else if (input != 0 && started) {
            zeros.push_back({start, i});
            // cout << start << " " << i << "\n";
            started = false;
            prev = input;
        } else {
            if (prev == -1) {
                prev = input;
                continue;
            } else if (abs(input - prev) > 1) {
                cout << 0;
                return 0;
            } else {
                prev = input;
            }
        }
    }
    if (arr.back() == 0) {
        zeros.push_back({start, n});
        // cout << start << " " << n << "\n";
    }
    ll cum = 1;
    for (int i = 0; i < zeros.size(); i++) {
        ll start = zeros[i].first;
        ll end = zeros[i].second;
        if (start != -1 && end != n) {
            ll s = arr[start];
            ll e = arr[end];
            ll c = end - start - 1;
            cum *= ways(c, s)[e];
            cum %= modulo;
        } else if (start == -1 && end == n) {
            if (n == 1) {
                cout << m;
                return 0;
            } else {
                ll sum = 0;
                for (ll s = 1; s <= m; s++) {
                    vector<ll> castration = ways(n-2, s);
                    for (ll e = 1; e <= m; e++) {
                        sum += castration[e];
                        sum %= modulo;
                    }
                }
                cum *= sum;
                cum %= modulo;
            }
        } else {
            ll sum = 0;
            ll s; 
            ll c = end - start - 2;
            if (start == -1) {
                s = arr[end];
            } else {
                s = arr[start]; 
            }
            vector<ll> castration = ways(c, s);
            for (ll e = 1; e <= m; e++) {
                sum += castration[e];
                sum %= modulo;
            }
            cum *= sum;
            cum %= modulo;
        }
    }

    cout << cum;

    return 0;
}