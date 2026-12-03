
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;

    cout << "Enter number of instructions: ";
    cin >> n;

    vector<string> code(n);
    vector<int> leader(n, 0);
    vector<int> block(n);

    cout << "Enter instructions:\n";
    cin.ignore();

    for (int i = 0; i < n; i++) {
        getline(cin, code[i]);
    }

    // Identify leaders
    leader[0] = 1;

    for (int i = 0; i < n; i++) {
        stringstream ss(code[i]);
        string word;
        ss >> word;

        if (word == "goto" || word == "if") {
            // Find the target instruction
            string target;

            if (word == "if") {
                string temp;
                ss >> temp >> temp >> target;
            } else {
                ss >> target;
            }

            int targetLine = stoi(target.substr(1)) - 1;

            if (targetLine >= 0 && targetLine < n)
                leader[targetLine] = 1;

            // Instruction after jump is also a leader
            if (i + 1 < n)
                leader[i + 1] = 1;
        }
    }

    // Construct basic blocks
    vector<vector<int>> blocks;
    int currentBlock = -1;

    for (int i = 0; i < n; i++) {
        if (leader[i]) {
            blocks.push_back({});
            currentBlock++;
        }

        blocks[currentBlock].push_back(i);
        block[i] = currentBlock;
    }

    // Display basic blocks
    cout << "\nBASIC BLOCKS\n";

    for (int i = 0; i < blocks.size(); i++) {
        cout << "\nB" << i + 1 << ":\n";

        for (int j : blocks[i]) {
            cout << j + 1 << ". " << code[j] << endl;
        }
    }

    // Generate CFG connections
    cout << "\nCONTROL FLOW GRAPH\n";

    for (int i = 0; i < blocks.size(); i++) {
        int last = blocks[i].back();

        stringstream ss(code[last]);
        string word;
        ss >> word;

        cout << "B" << i + 1 << " -> ";

        if (word == "goto") {
            string target;
            ss >> target;

            int line = stoi(target.substr(1)) - 1;
            cout << "B" << block[line] + 1;
        }
        else if (word == "if") {
            string temp, target;
            ss >> temp >> temp >> target;

            int line = stoi(target.substr(1)) - 1;

            cout << "B" << block[line] + 1;

            if (i + 1 < blocks.size())
                cout << ", B" << i + 2;
        }
        else {
            if (i + 1 < blocks.size())
                cout << "B" << i + 2;
            else
                cout << "No successor";
        }

        cout << endl;
    }

    cout << "\nCFG generated successfully!\n";

    return 0;
}


