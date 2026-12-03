
#include <bits/stdc++.h>
using namespace std;

vector<string> nodes, op, leftChild, rightChild;
vector<string> variables;

int findNode(string name) {
    for (int i = 0; i < nodes.size(); i++) {
        if (nodes[i] == name)
            return i;
    }
    return -1;
}

int findExpression(string oper, int l, int r) {
    for (int i = 0; i < op.size(); i++) {
        if (op[i] == oper &&
            leftChild[i] == to_string(l) &&
            rightChild[i] == to_string(r))
            return i;
    }
    return -1;
}

int main() {
    int n;

    cout << "Enter number of statements: ";
    cin >> n;

    vector<string> result(n), a(n), oper(n), b(n);

    cout << "Enter statements (example: a = b + c):\n";

    for (int i = 0; i < n; i++) {
        string equal;
        cin >> result[i] >> equal >> a[i] >> oper[i] >> b[i];
    }

    // Build DAG
    for (int i = 0; i < n; i++) {
        int l = findNode(a[i]);
        if (l == -1) {
            l = nodes.size();
            nodes.push_back(a[i]);
            op.push_back("=");
            leftChild.push_back("-");
            rightChild.push_back("-");
        }

        int r = findNode(b[i]);
        if (r == -1) {
            r = nodes.size();
            nodes.push_back(b[i]);
            op.push_back("=");
            leftChild.push_back("-");
            rightChild.push_back("-");
        }

        int existing = findExpression(oper[i], l, r);

        if (existing != -1) {
            // Common expression found
            nodes[existing] = result[i];
        }
        else {
            int id = nodes.size();
            nodes.push_back(result[i]);
            op.push_back(oper[i]);
            leftChild.push_back(to_string(l));
            rightChild.push_back(to_string(r));
        }

        // Update variable name
        int old = findNode(result[i]);

        if (old != -1 && old != existing) {
            nodes[old] = "";
        }
    }

    // Display DAG
    cout << "\nDAG REPRESENTATION\n";

    for (int i = 0; i < nodes.size(); i++) {
        if (nodes[i] == "") continue;

        cout << "Node " << i << ": " << nodes[i];

        if (op[i] != "=")
            cout << " = " << op[i] << " (" 
                 << leftChild[i] << ", " << rightChild[i] << ")";

        cout << endl;
    }

    // Generate optimized code
    cout << "\nOPTIMIZED CODE\n";

    for (int i = 0; i < nodes.size(); i++) {
        if (nodes[i] == "") continue;

        if (op[i] != "=") {
            cout << nodes[i] << " = "
                 << nodes[stoi(leftChild[i])] << " "
                 << op[i] << " "
                 << nodes[stoi(rightChild[i])] << endl;
        }
    }

    cout << "\nDAG optimization completed successfully!\n";

    return 0;
}

