
#include <bits/stdc++.h>
using namespace std;

int priority(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// Convert infix expression into postfix
bool toPostfix(string s, vector<string> &postfix) {
    stack<char> st;
    bool needOperand = true;

    for (int i = 0; i < s.length();) {
        if (isspace(s[i])) {
            i++;
            continue;
        }

        if (isalnum(s[i]) || s[i] == '_') {
            if (!needOperand) return false;

            string word = "";
            while (i < s.length() &&
                  (isalnum(s[i]) || s[i] == '_')) {
                word += s[i++];
            }

            postfix.push_back(word);
            needOperand = false;
        }
        else if (s[i] == '(') {
            if (!needOperand) return false;
            st.push(s[i++]);
        }
        else if (s[i] == ')') {
            if (needOperand) return false;

            while (!st.empty() && st.top() != '(') {
                postfix.push_back(string(1, st.top()));
                st.pop();
            }

            if (st.empty()) return false;
            st.pop();
            i++;
            needOperand = false;
        }
        else if (s[i] == '+' || s[i] == '-' ||
                 s[i] == '*' || s[i] == '/') {
            if (needOperand) return false;

            while (!st.empty() && st.top() != '(' &&
                   priority(st.top()) >= priority(s[i])) {
                postfix.push_back(string(1, st.top()));
                st.pop();
            }

            st.push(s[i++]);
            needOperand = true;
        }
        else {
            return false;
        }
    }

    if (needOperand) return false;

    while (!st.empty()) {
        if (st.top() == '(') return false;
        postfix.push_back(string(1, st.top()));
        st.pop();
    }

    return true;
}

int main() {
    string expression;
    vector<string> postfix;

    cout << "Enter an expression: ";
    getline(cin, expression);

    if (!toPostfix(expression, postfix)) {
        cout << "Invalid expression!\n";
        return 0;
    }

    vector<string> code;
    vector<string> qOp, qArg1, qArg2, qResult;
    vector<string> tOp, tArg1, tArg2;

    stack<string> values, references;

    int temp = 1;

    // Generate all intermediate representations
    for (string token : postfix) {
        if (token == "+" || token == "-" ||
            token == "*" || token == "/") {

            string b = values.top();
            values.pop();

            string a = values.top();
            values.pop();

            string refB = references.top();
            references.pop();

            string refA = references.top();
            references.pop();

            string result = "t" + to_string(temp++);

            // Three Address Code
            code.push_back(result + " = " + a + " " +
                           token + " " + b);

            // Quadruples
            qOp.push_back(token);
            qArg1.push_back(a);
            qArg2.push_back(b);
            qResult.push_back(result);

            // Triples
            int index = tOp.size();
            tOp.push_back(token);
            tArg1.push_back(refA);
            tArg2.push_back(refB);

            values.push(result);
            references.push("(" + to_string(index) + ")");
        }
        else {
            values.push(token);
            references.push(token);
        }
    }

    cout << "\nTHREE ADDRESS CODE (TAC)\n";
    for (int i = 0; i < code.size(); i++) {
        cout << code[i] << endl;
    }

    cout << "\nQUADRUPLES\n";
    cout << "No.\tOp\tArg1\tArg2\tResult\n";

    for (int i = 0; i < qOp.size(); i++) {
        cout << i << "\t" << qOp[i] << "\t"
             << qArg1[i] << "\t" << qArg2[i]
             << "\t" << qResult[i] << endl;
    }

    cout << "\nTRIPLES\n";
    cout << "No.\tOp\tArg1\tArg2\n";

    for (int i = 0; i < tOp.size(); i++) {
        cout << i << "\t" << tOp[i] << "\t"
             << tArg1[i] << "\t" << tArg2[i] << endl;
    }

    cout << "\nINDIRECT TRIPLES\n";
    cout << "Pointer\tTriple No.\n";

    for (int i = 0; i < tOp.size(); i++) {
        cout << i << "\t" << i << endl;
    }

    cout << "\nIntermediate code generated successfully!\n";

    return 0;
}

