#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day2/input.txt");

    string waypoints; input >> waypoints;

    unordered_map<char, ll> mp = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    ll ans = 0, curLocation = 0;
    for (char waypoint : waypoints) {
        if (curLocation < mp[waypoint]) {
            ans += mp[waypoint] - curLocation;
        }
        else {
            ans += 6 - curLocation + mp[waypoint];
        }

        curLocation = mp[waypoint];
    }

    cout << ans << "\n";
}

