#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day3/input.txt");

    vector<string> grid;

    string row;
    while (input >> row) {
        grid.push_back(row);
    }

    set<pair<ll,ll>> trees;

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            if (grid[i][j] == '#') trees.insert({i, j});
        }
    }

    ll ans = 0;
    for (auto& [x, y] : trees) {
        for (int k = 1; x + k < grid.size() && y + k < grid[0].size(); ++k) {
            if (trees.contains({x + k, y}) && trees.contains({x, y + k}) && trees.contains({x + k, y + k})) ++ans;
        }
    }

    cout << ans << "\n";
}

