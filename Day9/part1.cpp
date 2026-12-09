#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll RIGHT = 0, LEFT = 1, DOWN = 2, UP = 3;

vector<string> grid;

vector<pair<ll,ll>> moves = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
bool doesConnect(ll curI, ll curJ, ll direction) {
    ll adjI = curI + moves[direction].first, adjJ = curJ + moves[direction].second;
    if (adjI < 0 || adjI >= grid.size() || adjJ < 0 || adjJ >= grid[0].size()) return false;
    if (grid[adjI][adjJ] == '#') return false;

    switch (direction) {
        case RIGHT:
            return grid[adjI][adjJ] == '7' || grid[adjI][adjJ] == 'J' || grid[adjI][adjJ] == '-';
        case LEFT:
            return grid[adjI][adjJ] == 'F' || grid[adjI][adjJ] == 'L' || grid[adjI][adjJ] == '-';
        case DOWN:
            return grid[adjI][adjJ] == 'L' || grid[adjI][adjJ] == 'J' || grid[adjI][adjJ] == '|';
        case UP:
            return grid[adjI][adjJ] == 'F' || grid[adjI][adjJ] == '7' || grid[adjI][adjJ] == '|';
    }
}

bool isEmpty(ll curI, ll curJ, ll direction) {
    ll adjI = curI + moves[direction].first, adjJ = curJ + moves[direction].second;

    if (adjI < 0 || adjI >= grid.size() || adjJ < 0 || adjJ >= grid[0].size()) return false;
    return grid[adjI][adjJ] == '.';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day9/input.txt");

    string s;
    while (input >> s) {
        grid.push_back(s);
    }

    bool changed = true;

    while (changed) {
        changed = false;

        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[0].size(); ++j) {
                if (grid[i][j] == '.') {
                    ll connectionCount = 0, connections = 0;
                    ll dotCount = 0, dotPlaces = 0;
                    for (int direction = 0; direction < 4; ++direction) {
                        bool connects = doesConnect(i, j, direction);
                        bool empty = isEmpty(i, j, direction);

                        if (connects) {
                            ++connectionCount;

                            connections += (1 << direction);
                        }

                        if (empty) {
                            ++dotCount;

                            dotPlaces += (1 << direction);
                        }
                    }

                    if ((dotCount == 2  && connectionCount == 0) || (dotCount == 1 && connectionCount == 1)) {
                        connectionCount += dotCount;
                        connections += dotPlaces;
                    }

                    if (connectionCount == 2) {
                        changed = true;

                        if (connections == (1 << UP) + (1 << DOWN)) {
                            grid[i][j] = '|';
                        }
                        if (connections == (1 << RIGHT) + (1 << LEFT)) {
                            grid[i][j] = '-';
                        }
                        if (connections == (1 << RIGHT) + (1 << DOWN)) {
                            grid[i][j] = 'F';
                        }
                        if (connections == (1 << LEFT) + (1 << DOWN)) {
                            grid[i][j] = '7';
                        }
                        if (connections == (1 << RIGHT) + (1 << UP)) {
                            grid[i][j] = 'L';
                        }
                        if (connections == (1 << LEFT) + (1 << UP)) {
                            grid[i][j] = 'J';
                        }
                    }
                }
            }
        }
    }

    ll ans = 0;
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            ll posFactor = 1 + i + 1000 * j;

            switch (grid[i][j]) {
                case '|':
                    ans += 2 * posFactor;
                    break;
                case '-':
                    ans +=  3 * posFactor;
                    break;
                case 'F':
                    ans += 5 * posFactor;
                    break;
                case '7':
                    ans += 7 * posFactor;
                    break;
                case 'L':
                    ans += 11 * posFactor;
                    break;
                case 'J':
                    ans += 13 * posFactor;
                    break;
                default:
                    break;
            }
        }
    }


    cout << ans << "\n";
}