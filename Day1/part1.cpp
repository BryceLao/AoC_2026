#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day1/input.txt");

    unordered_map<ll,ll> mp;

    ll num;
    while (input >> num) {
        mp[num]++;
    }

    vector<pair<ll,ll>> appear;
    for (auto& [key, val] : mp) {
        appear.emplace_back(val, key);
    }

    sort(appear.rbegin(), appear.rend());

    cout << appear[0].second * appear[1].second * appear[2].second << "\n";
}

