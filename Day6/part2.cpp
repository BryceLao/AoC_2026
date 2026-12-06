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

    vector<pair<ll,ll>> bottoms;
    for (int i = 0; i < corners.size(); ++i) {
        for (int j = 0; j < corners.size(); ++j) {
            if (i != j && distances[i][corners[j]] == 40) {
                bottoms.emplace_back(i, j);
            }
        }
    }

    for (auto [corner1, corner2] : bottoms) {
        vector<bool> vis(MAX_NUM);
        vector<pair<ll,ll>> coords(MAX_NUM);

        queue<tuple<ll,ll,ll>> q;
        q.emplace(0, 0, corners[corner1]);

        while (!q.empty()) {
            ll curNode = get<2>(q.front());
            pair<ll,ll> coordinates = {get<0>(q.front()), get<1>(q.front())};
            q.pop();

            if (vis[curNode]) continue;
            vis[curNode] = true;
            coords[curNode] = coordinates;

            ll curSumDistance = distances[corner1][curNode] + distances[corner2][curNode];

            for (ll adjNode : adj[curNode]) {
                if (!vis[adjNode]) {
                    ll sumDistance = distances[corner1][adjNode] + distances[corner2][adjNode];

                    if (sumDistance > curSumDistance) {
                        q.emplace(coordinates.first, coordinates.second + 1, adjNode);
                    }
                    else {
                        q.emplace(coordinates.first + 1, coordinates.second, adjNode);
                    }
                }
            }
        }

        pair<ll,ll> offset1 = {47 - coords[1].first, 30 - coords[1].second};
        pair<ll,ll> offset2 = {29 - coords[2].first, 59 - coords[2].second};
        pair<ll,ll> offset3 = {56 - coords[3].first, 35 - coords[3].second};

        if (offset1.first == offset2.first && offset2.first == offset3.first &&
            offset1.second == offset2.second && offset2.second == offset3.second) {
            pair<ll,ll> ansCoords = coords[2026];

            cout << ansCoords.first + offset1.first << " " << ansCoords.second + offset1.second << "\n";
        }
    }
}