#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const ll MAX_LOCATIONS = 2000;
const double EPS = 1e-6;
const string TARGET = "X";

void solve(vector<vector<double>> matrix, vector<double> solutions, vector<double>& ans) {
    ll rowCount = matrix.size();
    ll colCount = matrix[0].size();

    vector<ll> answerRow(colCount, -1);
    for (ll curCol = 0, curRow = 0; curCol < colCount && curRow < rowCount; ++curCol) {
        ll selectedRow = curRow;
        for (ll i = selectedRow; i < rowCount; ++i) {
            if (abs(matrix[i][curCol]) > abs(matrix[selectedRow][curCol])) {
                selectedRow = i;
            }
        }

        if (abs(matrix[selectedRow][curCol]) < EPS) continue;

        answerRow[curCol] = curRow;
        for (ll i = 0; i < colCount; ++i) {
            swap(matrix[curRow][i], matrix[selectedRow][i]);
        }
        swap(solutions[curRow], solutions[selectedRow]);

        for (ll i = 0; i < rowCount; ++i) {
            if (i != curRow) {
                double multiplier = matrix[i][curCol] / matrix[curRow][curCol];
                if (multiplier == 0) continue;

                for (int j = curCol; j < colCount; ++j) {
                    matrix[i][j] -= matrix[curRow][j] * multiplier;
                }
                solutions[i] -= solutions[curRow] * multiplier;
            }
        }

        ++curRow;
    }

    ans.assign(colCount, 0);
    for (int curCol = 0; curCol < colCount; ++curCol) {
        if (answerRow[curCol] != -1) {
            ans[curCol] = solutions[answerRow[curCol]] / matrix[answerRow[curCol]][curCol];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day7/input.txt");

    vector<vector<double>> matrix;
    vector<vector<double>> solutions(2);
    unordered_map<string, ll> translate;
    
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

            if (!translate.contains(s)) translate[s] = translate.size();
            ll curIndex = translate[s];

            vector<double> curEq(MAX_LOCATIONS);
            curEq[curIndex]= 1;

            matrix.push_back(curEq);
            solutions[0].push_back(stod(coordinates[0])); solutions[1].push_back(stod(coordinates[1]));
        }
        else if (trash == "between") {
            string n1, n2;
            input >> n1 >> trash >> n2;

            if (!translate.contains(s)) translate[s] = translate.size();
            if (!translate.contains(n1)) translate[n1] = translate.size();
            if (!translate.contains(n2)) translate[n2] = translate.size();

            ll xIndex = translate[s], yIndex = translate[n1], zIndex = translate[n2];

            vector<double> curEq(MAX_LOCATIONS);
            curEq[xIndex] = 2; curEq[yIndex] = curEq[zIndex] = -1;

            matrix.push_back(curEq);
            solutions[0].push_back(0); solutions[1].push_back(0);
        }
        else {
            stringstream ss(trash);

            vector<string> coordinates;
            while (getline(ss, trash, ',')) {
                coordinates.push_back(trash);
            }

            input >> trash >> trash;

            if (!translate.contains(s)) translate[s] = translate.size();
            if (!translate.contains(trash)) translate[trash] = translate.size();

            ll xIndex = translate[s], yIndex = translate[trash];

            vector<double> curEq(MAX_LOCATIONS);
            curEq[xIndex] = 1; curEq[yIndex] = -1;

            matrix.push_back(curEq);
            solutions[0].push_back(stod(coordinates[0])); solutions[1].push_back(stod(coordinates[1]));
        }
    }

    for (auto& row : matrix) {
        row.resize(translate.size());
    }

    vector<vector<double>> ans(2);
    solve(matrix, solutions[0], ans[0]);
    solve(matrix, solutions[1], ans[1]);

    cout << ans[0][translate[TARGET]] << " " << ans[1][translate[TARGET]] << "\n";
}