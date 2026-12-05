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

vector<Move> moves;
unordered_set<ll> reachable;
ll ans = 0;

void solve(ll curNum, ll movesDone, ll maxMoves) {
    if (movesDone == maxMoves + 1) return;

    if (!reachable.contains(curNum)) {
        ans += curNum;
        reachable.insert(curNum);
    }

    for (Move curMove : moves) {
        ll newNum = 0;

        if (curMove.moveType == Back) {
            newNum = curNum / 10;
        }
        else if (curMove.moveType == Oct && curNum != 0) {
            ll tempNum = curNum;
            string octNum;

            while (tempNum > 0) {
                octNum += to_string(tempNum % 8);
                tempNum /= 8;
            }

            reverse(octNum.begin(), octNum.end());

            newNum = stoll(octNum);
        }
        else if (curMove.moveType == Multiply) {
            newNum = curNum * curMove.num1;
        }
        else if (curMove.moveType == Divide) {
            newNum = curNum / curMove.num1;
        }
        else if (curMove.moveType == Convert) {
            string tempNum = to_string(curNum);

            char fromNum = curMove.num1 + '0', toNum = curMove.num2 + '0';

            for (char& c : tempNum) {
                if (c == fromNum) c = toNum;
            }

            newNum = stoll(tempNum);
        }
        else {
            newNum = curNum * 10 + curMove.num1;
        }

        solve(newNum, movesDone + 1, maxMoves);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day5/input.txt");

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

    solve(0, 0, 3);

    cout << ans << "\n";
}

