#include <bits/stdc++.h>

using namespace std;
using ll = long long;

enum NodeType {
    atNode,
    fromNode,
    betweenNode
};

struct Node {
    NodeType nodeType;
    pair<ll,ll> location;
    string n1, n2;
};

unordered_map<string, Node> nodes;
unordered_map<string, pair<ll,ll>> locations;

void dfs(string& curNode) {
    if (locations.contains(curNode)) return;

    if (nodes[curNode].nodeType == atNode) {
        locations[curNode] = nodes[curNode].location;
    }
    else if (nodes[curNode].nodeType == fromNode) {
        string& newNode = nodes[curNode].n1;
        dfs(newNode);

        locations[curNode] = {
            nodes[curNode].location.first + locations[newNode].first,
            nodes[curNode].location.second + locations[newNode].second};
    }
    else {
        string& newNode1 = nodes[curNode].n1;
        string& newNode2 = nodes[curNode].n2;

        dfs(newNode1);
        dfs(newNode2);

        locations[curNode] = {
            (locations[newNode1].first + locations[newNode2].first) / 2,
            (locations[newNode1].second + locations[newNode2].second) / 2
        };
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day7/input.txt");

    string s;
    while (input >> s) {
        string trash; input >> trash >> trash;

        if (trash == "at") {
            string coords; input >> coords;
            stringstream ss(coords);

            vector<string> coordinates;
            while (getline(ss, coords, ',')) {
                coordinates.push_back(coords);
            }

            Node newNode = {.nodeType = atNode, .location = {stoll(coordinates[0]), stoll(coordinates[1])}};
            nodes[s] = newNode;
        }
        else if (trash == "between") {
            string n1, n2;
            input >> n1 >> trash >> n2;

            Node newNode = {.nodeType = betweenNode, .n1 = n1, .n2 = n2};
            nodes[s] = newNode;
        }
        else {
            stringstream ss(trash);

            vector<string> coordinates;
            while (getline(ss, trash, ',')) {
                coordinates.push_back(trash);
            }

            input >> trash >> trash;

            Node newNode = {.nodeType = fromNode, .location = {stoll(coordinates[0]), stoll(coordinates[1])}, .n1 = trash};
            nodes[s] = newNode;
        }
    }
    string shovel = "SHOVEL";
    dfs(shovel);

    cout << locations[shovel].first << " " << locations[shovel].second << "\n";
}