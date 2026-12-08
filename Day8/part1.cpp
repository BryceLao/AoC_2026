#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day8/input.txt");
    string seed, trash;
    string start, length;

    input >> trash >> seed >> trash >> trash >> start >> trash  >> trash >> length;

    ll curOperation = 1;
    while (seed.size() < stoll(start) + stoll(length)) {
        string temp = seed.substr(curOperation - 1, curOperation);
        reverse(temp.begin(), temp.end());

        seed += temp;
        ++curOperation;
    }

    cout << seed.substr(stoll(start) - 1, stoll(length)) << "\n";
}