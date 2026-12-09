#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll RIGHT = 0, LEFT = 1, DOWN = 2, UP = 3;
vector<pair<ll,ll>> moves = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

vector<string> grid;
ll totalCells = 0;

struct Node {
    pair<ll,ll> val;
    ll size;
};

vector<vector<Node>> dsu;

void makeNode(ll curI, ll curJ){
    dsu[curI][curJ] = {.val = {curI, curJ}, .size = 1};
}

pair<ll,ll> findNode(ll curI, ll curJ) {
    if (curI == dsu[curI][curJ].val.first && curJ == dsu[curI][curJ].val.second) return dsu[curI][curJ].val;
    return findNode(dsu[curI][curJ].val.first, dsu[curI][curJ].val.second);
}

void mergeNode(ll x1, ll y1, ll x2, ll y2) {
    pair<ll,ll> n1 = findNode(x1, y1), n2 = findNode(x2, y2);
    if (n1 == n2) return;

    if (dsu[n1.first][n1.second].size < dsu[n2.first][n2.second].size)
        swap(n1, n2);

    dsu[n2.first][n2.second].val = n1;
    dsu[n1.first][n1.second].size += dsu[n2.first][n2.second].size;
}

void makeConnections(ll curI, ll curJ) {
    for (int direction = 0; direction < 4; ++direction) {
        char c = grid[curI][curJ];

        bool connects = (direction == RIGHT && (c == '-' || c == 'F' || c == 'L')) ||
                        (direction == LEFT && (c == '-' || c == '7' || c == 'J')) ||
                        (direction == DOWN && (c == '|' || c == 'F' || c == '7')) ||
                        (direction == UP && (c == '|' || c == 'L' || c == 'J'));

        if (!connects) continue;

        ll adjI = curI + moves[direction].first, adjJ = curJ + moves[direction].second;
        if (adjI < 0 || adjI >= grid.size() || adjJ < 0 || adjJ >= grid[0].size()) continue;
        if (grid[adjI][adjJ] == '#') continue;

        mergeNode(curI, curJ, adjI, adjJ);
    }
}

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

bool canGo(ll curI, ll curJ, ll direction) {
    ll adjI = curI + moves[direction].first, adjJ = curJ + moves[direction].second;
    if (adjI < 0 || adjI >= grid.size() || adjJ < 0 || adjJ >= grid[0].size()) return false;
    if (grid[adjI][adjJ] == '#') return false;

    if (grid[adjI][adjJ] == '.') {
        pair<ll,ll> a = findNode(curI, curJ), b = findNode(adjI, adjJ);
        if (a != b) return true;

        return dsu[a.first][a.second].size == totalCells;
    }

    return doesConnect(curI, curJ, direction);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day9/input.txt");

    string s;
    while (input >> s) {
        grid.push_back(s);
    }

    dsu.resize(grid.size(), vector<Node>(grid[0].size()));
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            makeNode(i, j);

            if (grid[i][j] != '#') ++totalCells;
        }
    }

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            makeConnections(i, j);
        }
    }

    bool changed = true;

    while (changed) {
        changed = false;

        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[0].size(); ++j) {
                if (grid[i][j] == '.') {
                    vector<char> options = {'|', '-', 'F', '7', 'L', 'J'};
                    ll possibilities = 0;
                    char selected = '.';

                    for (char c : options) {
                        bool canPlace = false;

                        switch (c) {
                            case '|':
                                canPlace = canGo(i, j, UP) && canGo(i, j, DOWN) &&
                                    !doesConnect(i, j, LEFT) && !doesConnect(i, j, RIGHT);
                                break;
                            case '-':
                                canPlace = canGo(i, j, LEFT) && canGo(i, j, RIGHT) &&
                                    !doesConnect(i, j, UP) && !doesConnect(i, j, DOWN);
                                break;
                            case 'F':
                                canPlace = canGo(i, j, RIGHT) && canGo(i, j, DOWN) &&
                                    !doesConnect(i, j, UP) && !doesConnect(i, j, LEFT);
                                break;
                            case '7':
                                canPlace = canGo(i, j, LEFT) && canGo(i, j, DOWN) &&
                                    !doesConnect(i, j, UP) && !doesConnect(i, j, RIGHT);
                                break;
                            case 'L':
                                canPlace = canGo(i, j, UP) && canGo(i, j, RIGHT) &&
                                    !doesConnect(i, j, LEFT) && !doesConnect(i, j, DOWN);
                                break;
                            case 'J':
                                canPlace = canGo(i, j, LEFT) && canGo(i, j, UP) &&
                                    !doesConnect(i, j, RIGHT) && !doesConnect(i, j, DOWN);
                                break;
                        }

                        if (canPlace) {
                            ++possibilities;
                            selected = c;
                        }
                    }

                    if (possibilities == 1) {
                        grid[i][j] = selected;
                        makeConnections(i, j);

                        changed = true;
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