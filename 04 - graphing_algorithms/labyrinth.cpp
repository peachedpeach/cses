#include <bits/stdc++.h>

using namespace std;
#define ll long long

int main() {
    ll n; cin >> n;
    ll m; cin >> m;
    vector<vector<char>> maze(n, vector<char>(m));
    vector<pair<ll,ll>> floor;
    pair<ll,ll> A;
    pair<ll,ll> B;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            char input; cin >> input;
            maze[i][j] = input;
            if (input != '#') {
                floor.push_back({i,j});
                if (input == 'A') {
                    A = {i,j};
                } else if (input == 'B') {
                    B = {i,j};
                }
            }
        }
    }

    vector<vector<pair<ll,ll>>> visited(n, vector<pair<ll,ll>>(m, {-1,-1}));
    visited[A.first][A.second] = {-2,-2};
    queue<pair<ll,ll>> q; q.push(A);
    bool found = false;
    vector<pair<ll,ll>> directions;
    directions.push_back({-1,0});
    directions.push_back({1,0});
    directions.push_back({0,1});
    directions.push_back({0,-1});
    while (q.size() > 0 && not(found)) {
        pair<ll,ll> curr = q.front(); q.pop();
        ll x = curr.first; ll y = curr.second;
        for (pair<ll,ll> dir : directions) {
            ll nx = x + dir.first; ll ny = y + dir.second;
            pair<ll,ll> coord = {nx, ny};
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && visited[nx][ny] == pair{-1LL,-1LL} && maze[nx][ny] != '#') {
                visited[nx][ny] = curr;
                if (coord == B) {
                    found = true;
                }
                q.push(coord);
            }
        }
    }

    if (found) {
        cout << "YES\n";
        pair<ll,ll> curr = B;
        vector<char> path;
        ll count = 0;
        map<pair<ll,ll>, char> direction = {
            {{-1,0}, 'D'},
            {{1,0}, 'U'},
            {{0,-1}, 'R'},
            {{0,1}, 'L'}
        };
        while (curr != A) {
            count++;
            pair<ll,ll> next = visited[curr.first][curr.second];
            pair<ll,ll> diff = {next.first - curr.first, next.second - curr.second};
            path.push_back(direction[diff]);
            curr = next;
        }

        cout << count << "\n";
        for (int i = path.size() - 1; i >= 0; i--) {
            cout << path[i];
        }
    } else {
        cout << "NO";
    }

    return 0;
}