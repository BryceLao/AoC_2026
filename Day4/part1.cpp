#include <bits/stdc++.h>

using namespace std;
using ll = long long;

bool isValid(ll instructionLength, string curBarcode) {
    string instructions = curBarcode.substr(0, instructionLength);

    for (int i = 0; i < curBarcode.length(); ++i) {
        if (curBarcode[i] != '?') {
            ll curInstruction = i % instructionLength;

            if (instructions[curInstruction] == '?') instructions[curInstruction] = curBarcode[i];
            else if (curBarcode[i] != instructions[curInstruction]) return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream input("Day4/input.txt");

    vector<string> barcodes;
    string s;
    while (input >> s) {
        barcodes.push_back(s);
    }

    ll ans = 0;
    for (string& barcode : barcodes) {
        for (int instructionLength = 1; instructionLength <= barcode.length(); ++instructionLength) {
            if (isValid(instructionLength, barcode)) {
                ans += instructionLength;
                break;
            }
        }
    }

    cout << ans << "\n";
}

