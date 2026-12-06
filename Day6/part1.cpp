#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MAX_NUM = 2100;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day6/input.txt");

    vector<vector<ll>> adj(MAX_NUM);
    string s;
    while (input >> s) {
        string curNode;
        while (s[curNode.length()] != '-') {
            curNode.push_back(s[curNode.length()]);
        }

        ll curIndex = curNode.length() + 1;
        while (curIndex < s.length()) {
            string adjNode;

            while (s[curIndex] != ',' || curIndex >= s.length()) {
                adjNode.push_back(s[curIndex]);
                ++curIndex;

                if (curIndex >= s.length()) break;
            }

            adj[stoll(curNode)].push_back(stoll(adjNode));
            adj[stoll(adjNode)].push_back(stoll(curNode));

            if (curIndex >= s.length()) break;
            if (s[curIndex] == ',') ++curIndex;
        }
    }

    vector<ll> corners;
    for (int i = 0; i < adj.size(); ++i) {
        if (adj[i].size() == 2) {
            corners.push_back(i);
        }
    }

    vector<vector<ll>> distances;
    for (ll corner : corners) {
        vector<ll> distance(MAX_NUM, INT64_MAX);
        vector<bool> vis(MAX_NUM);

        queue<pair<ll,ll>> q; q.emplace(0, corner);
        while (!q.empty()) {
            ll curNode = q.front().second, curDist = q.front().first; q.pop();

            if (vis[curNode]) continue;
            vis[curNode] = true;
            distance[curNode] = curDist;

            for (ll adjNode : adj[curNode]) {
                if (!vis[adjNode]) q.emplace(curDist + 1, adjNode);
            }
        }

        distances.push_back(distance);
    }

    ll ans = 0, minDistance = INT64_MAX;
    for (int i = 0; i < MAX_NUM; ++i) {
        ll maxDistance = -1;
        for (int j = 0; j < distances.size(); ++j) {
            maxDistance = max(maxDistance, distances[j][i]);
        }

        if (minDistance > maxDistance) {
            minDistance = maxDistance;
            ans = i;
        }
    }

    cout << ans << "\n";
}