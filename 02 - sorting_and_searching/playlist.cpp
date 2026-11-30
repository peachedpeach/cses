#include <bits/stdc++.h>

using namespace std;
#define ll long long

int main() {
    ll n; cin >> n;
    vector<ll> playlist(n);
    for (int i = 0; i < n; i++) {
        cin >> playlist[i];
    }

    map<ll,ll> visited; // <value, last index>
    ll left = 0;
    ll maximum = 0;
    for (ll right = 0; right < n; right++) {
        ll curr = playlist[right];
        if (visited.contains(curr)) {
            maximum = max(right - left, maximum);
            ll last = visited[curr];
            visited[curr] = right;
            for (int j = left; j < last; j++) {
                visited.erase(playlist[j]);
            }
            left = last + 1;
        } else {
            visited.insert({curr, right});
        }
    }

    maximum = max(n - left, maximum);

    cout << maximum;

    return 0;
}


/*

*/