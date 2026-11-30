#include <bits/stdc++.h>

using namespace std;
#define ll long long

struct node {
    ll id;
    node* boss;
    ll subordinates;
    vector<node*> children;

    node() : id(-1), boss(nullptr), subordinates(0), children({}) {}
};

ll count_sub(node& n) {
    if (n.children.size() == 0) {
        return 0;
    } else {
        ll count = 0;
        for (node* c : n.children)  {
            count += 1 + count_sub(*c);
        }
        n.subordinates = count;
        return count;
    }

}

int main() {
    ll n; cin >> n;
    vector<node> lookup(n+1);
    lookup[1].id = 1;

    for (ll id = 2; id <= n; id++) {
        ll boss_id; cin >> boss_id;
        lookup[id].id = id;
        lookup[boss_id].children.push_back(&lookup[id]);
    }

    count_sub(lookup[1]);

    for (ll id = 1; id <= n; id++) {
        cout << lookup[id].subordinates << " ";
    }

    return 0;
}