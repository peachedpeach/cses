#include <bits/stdc++.h>

using namespace std;
#define ll long long

int main() {
    ll n; cin >> n;
    ll m; cin >> m;
    ll maximum = 0;

    vector<ll> numbers(n);
    for (int i = 0; i < n; i++) {
        ll input; cin >> input;
        numbers[i] = input;
        maximum = max(maximum, input);
    }

    vector<pair<ll,ll>> swap(m);
    for (int i = 0; i < m; i++) {
        ll a; cin >> a;
        ll b; cin >> b;
        swap[i] = {a, b};
    }

    vector<ll> position(maximum+1, -1);
    for (int i = 0; i < n; i++) {
        position[numbers[i]] = i+1;
    }

    ll count = 0;
    ll start = false;
    ll prev;
    for (int i = 1; i <= maximum; i++) {
        if (position[i] == -1) {
            continue;
        } else if (start == false || position[i] > prev) {
            start = true;
            prev = position[i];
            continue;
        } else {
            prev = position[i];
            count++;
        }
    }

    count++;

    ll u;
    ll v;
    for (int k = 0; k < m; k++) {
        ll a = swap[k].first;
        ll b = swap[k].second;

        u = numbers[a-1];
        v = numbers[b-1];
        set<pair<ll,ll>> affected;
        if (u > 1) {
            affected.insert({u-1, u});
        } 
        if (u < n) {
            affected.insert({u, u+1});
        } 
        if (v > 1) {
            affected.insert({v-1, v});
        } 
        if (v < n) {
            affected.insert({v, v+1});
        } 

        ll before = 0;
        for (const auto& p : affected) {
            if (position[p.first] > position[p.second]) {
                before++;
            }
        }
        
        //swap start
        position[numbers[a-1]] = b;
        position[numbers[b-1]] = a;
        ll temp = numbers[a-1];
        numbers[a-1] = numbers[b-1];
        numbers[b-1] = temp;
        // swap end

        u = numbers[a-1];
        v = numbers[b-1];
        affected.clear();
        if (u > 1) {
            affected.insert({u-1, u});
        } 
        if (u < n) {
            affected.insert({u, u+1});
        } 
        if (v > 1) {
            affected.insert({v-1, v});
        } 
        if (v < n) {
            affected.insert({v, v+1});
        } 

        ll after = 0;
        for (const auto& p : affected) {
            if (position[p.first] > position[p.second]) {
                after++;
            }
        }

        count += after - before;
        
        cout << count << "\n";
    }

    return 0;
} 