#include <bits/stdc++.h>

using namespace std;
using ll = long long;

enum MoveType {
    Insert,
    Multiply,
    Divide,
    Convert,
    Oct,
    Back
};

struct Move {
    MoveType moveType;
    ll num1, num2;
};

vector<vector<ll>> adj(10000);
vector<bool> vis(10000);
ll ans = 0;

void dfs(ll curNode) {
    if (vis[curNode]) return;

    vis[curNode] = true;
    ans += curNode;

    for (ll nextNode : adj[curNode]) {
        dfs(nextNode);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day5/input.txt");

    vector<Move> moves;
    string move;
    while (input >> move) {
        if (move == "[oct]") moves.push_back(Move {.moveType = Oct});
        else if (move == "[bksp]") moves.push_back(Move {.moveType = Back});
        else if (move.substr(0, 2) == "[*") {
            ll num = stoll(move.substr(2, 1));

            moves.push_back(Move{.moveType = Multiply, .num1 = num});
        }
        else if (move.substr(0, 2) == "[/") {
            ll num = stoll(move.substr(2, 1));

            moves.push_back(Move{.moveType = Divide, .num1 = num});
        }
        else if (move.substr(2, 2) == "->") {
            ll num1 = stoll(move.substr(1, 1));
            ll num2 = stoll(move.substr(4, 1));

            moves.push_back(Move{.moveType = Convert, .num1 = num1, .num2 = num2});
        }
        else {
            ll num = stoll(move.substr(1, 1));

            moves.push_back(Move{.moveType = Insert, .num1 = num});
        }
    }

    for (int startingNode = 0; startingNode < 10000; ++startingNode) {
        for (Move curMove : moves) {
            ll nextNode = 0;

            if (curMove.moveType == Back) {
                nextNode = startingNode / 10;
            }
            else if (curMove.moveType == Oct && startingNode != 0) {
                ll tempNum = startingNode;
                string octNum;

                while (tempNum > 0) {
                    octNum += to_string(tempNum % 8);
                    tempNum /= 8;
                }

                reverse(octNum.begin(), octNum.end());

                nextNode = stoll(octNum);
            }
            else if (curMove.moveType == Multiply) {
                nextNode = startingNode * curMove.num1;
            }
            else if (curMove.moveType == Divide) {
                nextNode = startingNode / curMove.num1;
            }
            else if (curMove.moveType == Convert) {
                string tempNum = to_string(startingNode);

                char fromNum = curMove.num1 + '0', toNum = curMove.num2 + '0';

                for (char& c : tempNum) {
                    if (c == fromNum) c = toNum;
                }

                nextNode = stoll(tempNum);
            }
            else {
                nextNode = startingNode * 10 + curMove.num1;
            }

            if (nextNode < 10000) adj[startingNode].push_back(nextNode);
        }
    }

    dfs(0);

    cout << ans << "\n";
}

