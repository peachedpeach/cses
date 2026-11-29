#include <bits/stdc++.h>

using namespace std;
#define ll long long

int main() {
    ll n; ll m; cin >> n; cin >> m;
    vector<pair<ll, ll>> floor;
    vector<vector<char>> building(n, vector<char>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char input; cin >> input;
            building[i][j] = input;
            if (input == '.') {
                floor.push_back({i,j});
            }
        }
    }

    vector<pair<ll,ll>> directions;
    directions.push_back({-1,0});
    directions.push_back({1,0});
    directions.push_back({0,1});
    directions.push_back({0,-1});

    ll counter = 0;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    for (int i = 0; i < floor.size(); i++) {
        pair<ll,ll> beginning = floor[i];
        if (visited[beginning.first][beginning.second]) {
            continue;
        }

        queue<pair<ll,ll>> q; q.push(beginning);
        visited[beginning.first][beginning.second] = true;
        while (q.size() > 0) {
            pair<ll,ll> curr = q.front(); q.pop();
            ll x = curr.first; ll y = curr.second;
            for (pair<ll,ll> dir : directions) {
                ll nx = x + dir.first; ll ny = y + dir.second;
                pair<ll,ll> coord = {nx, ny};
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && visited[nx][ny] == false && building[nx][ny] == '.') {
                    visited[nx][ny] = true;
                    q.push(coord);
                }
            }
        }   
        counter++;
    }

    cout << counter;
    return 0;
}