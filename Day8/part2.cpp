#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll ADDITION = 100000000000000;
const ll MAXOPERATION = 14142137;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day8/input.txt");
    string seed, trash;
    string start, length;

    input >> trash >> seed >> trash >> trash >> start >> trash  >> trash >> length;

    ll OFFSET = ADDITION - ((MAXOPERATION - 1) * (MAXOPERATION - 2) / 2) - seed.length();

    ll curOperation = 1;
    while (seed.size() <= 2 * MAXOPERATION) {
        string temp = seed.substr(curOperation - 1, curOperation);
        reverse(temp.begin(), temp.end());

        seed += temp;
        ++curOperation;
    }

    string ans = seed.substr(MAXOPERATION - 1, MAXOPERATION);
    reverse(ans.begin(), ans.end());

    cout << ans.substr(OFFSET + stoll(start) + 1, stoll(length)) << "\n";
}