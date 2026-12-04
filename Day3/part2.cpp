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

    map<pair<ll,ll>, unordered_map<ll, set<pair<ll,ll>>>> distances;

    for (auto& [x, y] : trees) {
        for (auto& [otherX, otherY] : trees) {
            if (otherX == x && otherY == y) continue;
            if (otherX < x || (otherX == x && otherY > y)) continue;

            ll distance = pow(otherX - x, 2) + pow(otherY - y, 2);
            distances[{x, y}][distance].insert({otherX, otherY});
        }
    }

    ll ans = 0;
    for (auto& [x, y] : trees) {
        for (auto& [distance, possibleTrees] : distances[{x, y}]) {
            set<pair<pair<ll,ll>, pair<ll,ll>>> squaresChecked;

            for (auto& treeOne : possibleTrees) {
                for (auto& treeTwo : possibleTrees) {
                    if (treeOne.first == treeTwo.first && treeOne.second == treeTwo.second) continue;
                    if (squaresChecked.contains({treeOne, treeTwo})) continue;

                    for (auto& possibleTree : distances[treeOne][distance]) {
                        if (!distances[treeTwo][distance].contains(possibleTree)) continue;
                        if (squaresChecked.contains({treeOne, possibleTree})
                            || squaresChecked.contains({treeTwo, possibleTree})) continue;

                        ll diag1 = pow(x - possibleTree.first, 2) + pow(y - possibleTree.second, 2);
                        ll diag2 = pow(treeOne.first - treeTwo.first, 2) + pow(treeOne.second - treeTwo.second, 2);

                        if (diag1 == diag2) {
                            ++ans;

                            squaresChecked.insert({treeTwo, treeOne});
                            squaresChecked.insert({possibleTree, treeOne});
                            squaresChecked.insert({possibleTree, treeTwo});
                        }
                    }
                }
            }
        }
    }

    cout << ans << "\n";
}

