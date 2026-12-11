#include <bits/stdc++.h>

using namespace std;
using ll = long long;

vector<pair<ll,ll>> moves = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day10/input.txt");

    vector<vector<string>> regions;
    string s;
    while (input >> s) {
        vector<string> grid = {s};

        while (true) {
            grid.push_back(s);
            input >> s;

            if (count(s.begin(), s.end(), '#') == s.length()) {
                grid.push_back(s);
                break;
            }
        }

        regions.push_back(grid);
    }

    ll ans = 1;
    for (auto& grid : regions) {
        queue<tuple<ll,ll,ll>> q;
        vector vis(grid.size(), vector<bool>(grid[0].size()));

        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[0].size(); ++j) {
                if (grid[i][j] == '@') q.emplace(i, j, 0);
            }
        }

        vector distances(grid.size(), vector<ll>(grid[0].size()));
        while (!q.empty()) {
            tuple<ll,ll, ll> coords = q.front(); q.pop();
            ll curI = get<0>(coords), curJ = get<1>(coords), distance = get<2>(coords);

            for (int i = 0; i < moves.size(); ++i) {
                ll adjI = curI + moves[i].first, adjJ = curJ + moves[i].second;

                if (adjI < 0 || adjI >= grid.size() || adjJ < 0 || adjJ >= grid[0].size()) continue;
                if (grid[adjI][adjJ] == '#') continue;

                distances[adjI][adjJ] = distance + 1;
                if (!vis[adjI][adjJ] && grid[adjI][adjJ] != 'S') {
                    vis[adjI][adjJ] = true;
                    q.emplace(adjI, adjJ, distance + 1);
                }
            }
        }

        ll sum = 0;
        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[0].size(); ++j) {
                if (grid[i][j] == 'S') sum += distances[i][j];
            }
        }

        ans *= sum;
    }

    cout << ans << "\n";
}