
#include <bits/stdc++.h>
using namespace std;

vector<char> lhs, nt, t;
vector<string> rhs;
vector<int> ip, idot;
vector<char> ilook;
vector<vector<int>> states;

bool firstSet[128][128];
string ACTION[200][128];
int GOTO_TABLE[200][128];

int n;
char start, aug;
bool conflict = false;

bool isNT(char c) {
    return find(nt.begin(), nt.end(), c) != nt.end();
}

void addItem(vector<int> &s, int p, int d, char l) {
    for (int i : s)
        if (ip[i] == p && idot[i] == d && ilook[i] == l)
            return;

    ip.push_back(p);
    idot.push_back(d);
    ilook.push_back(l);
    s.push_back(ip.size() - 1);
}

// Calculate FIRST sets
void findFirst() {
    bool change = true;

    while (change) {
        change = false;

        for (int i = 0; i < n; i++) {
            bool eps = true;

            for (char c : rhs[i]) {
                if (c == '#') break;

                if (!isNT(c)) {
                    if (!firstSet[lhs[i]][c])
                        firstSet[lhs[i]][c] = change = true;
                    eps = false;
                    break;
                }

                for (int k = 0; k < 128; k++)
                    if (k != '#' && firstSet[c][k] &&
                        !firstSet[lhs[i]][k])
                        firstSet[lhs[i]][k] = change = true;

                if (!firstSet[c]['#']) {
                    eps = false;
                    break;
                }
            }

            if (eps && !firstSet[lhs[i]]['#'])
                firstSet[lhs[i]]['#'] = change = true;
        }
    }
}

// FIRST of a string
void firstString(string s, bool r[]) {
    fill(r, r + 128, false);
    bool eps = true;

    for (char c : s) {
        if (c == '#') {
            r['#'] = true;
            break;
        }

        if (!isNT(c)) {
            r[c] = true;
            eps = false;
            break;
        }

        for (int k = 0; k < 128; k++)
            if (k != '#' && firstSet[c][k])
                r[k] = true;

        if (!firstSet[c]['#']) {
            eps = false;
            break;
        }
    }

    if (eps) r['#'] = true;
}

// Closure
void closure(vector<int> &s) {
    for (int i = 0; i < s.size(); i++) {
        int x = s[i], p = ip[x], d = idot[x];

        if (d == rhs[p].size()) continue;

        char c = rhs[p][d];
        if (!isNT(c)) continue;

        bool r[128];
        firstString(rhs[p].substr(d + 1) + ilook[x], r);

        for (int j = 0; j < n; j++)
            if (lhs[j] == c)
                for (int k = 0; k < 128; k++)
                    if (r[k] && k != '#')
                        addItem(s, j, 0, k);
    }
}

// GOTO
vector<int> goTo(vector<int> s, char c) {
    vector<int> r;

    for (int x : s) {
        int p = ip[x], d = idot[x];

        if (d < rhs[p].size() && rhs[p][d] == c)
            addItem(r, p, d + 1, ilook[x]);
    }

    if (!r.empty()) closure(r);
    return r;
}

bool same(vector<int> a, vector<int> b) {
    if (a.size() != b.size()) return false;

    for (int x : a) {
        bool found = false;

        for (int y : b)
            if (ip[x] == ip[y] && idot[x] == idot[y] &&
                ilook[x] == ilook[y])
                found = true;

        if (!found) return false;
    }
    return true;
}

int getState(vector<int> s) {
    for (int i = 0; i < states.size(); i++)
        if (same(states[i], s)) return i;

    return -1;
}

// Canonical collection
void constructStates() {
    vector<int> s;
    addItem(s, 0, 0, '$');
    closure(s);
    states.push_back(s);

    for (int i = 0; i < states.size(); i++)
        for (int c = 0; c < 128; c++) {
            vector<int> r = goTo(states[i], c);

            if (!r.empty() && getState(r) == -1)
                states.push_back(r);
        }
}

// Display item sets
void displayStates() {
    cout << "\nLR(1) ITEM SETS\n";

    for (int i = 0; i < states.size(); i++) {
        cout << "\nI" << i << ":\n";

        for (int x : states[i]) {
            int p = ip[x], d = idot[x];

            cout << lhs[p] << " -> ";

            for (int j = 0; j <= rhs[p].size(); j++) {
                if (j == d) cout << ".";
                if (j < rhs[p].size()) cout << rhs[p][j];
            }

            cout << ", " << ilook[x] << endl;
        }
    }
}

// Add ACTION entry
void addAction(int i, char c, string a) {
    if (ACTION[i][c] != "" && ACTION[i][c] != a)
        conflict = true;
    else
        ACTION[i][c] = a;
}

// Construct parsing tables
void constructTables() {
    for (int i = 0; i < 200; i++)
        for (int j = 0; j < 128; j++)
            GOTO_TABLE[i][j] = -1;

    for (int i = 0; i < states.size(); i++)
        for (int x : states[i]) {
            int p = ip[x], d = idot[x];

            if (d < rhs[p].size()) {
                char c = rhs[p][d];
                int j = getState(goTo(states[i], c));

                if (isNT(c)) GOTO_TABLE[i][c] = j;
                else addAction(i, c, "s" + to_string(j));
            }
            else if (p == 0 && ilook[x] == '$')
                addAction(i, '$', "acc");
            else
                addAction(i, ilook[x], "r" + to_string(p));
        }
}

// Display tables
void displayTables() {
    cout << "\nACTION TABLE\nState\t";

    for (char c : t) cout << c << "\t";
    cout << endl;

    for (int i = 0; i < states.size(); i++) {
        cout << i << "\t";

        for (char c : t)
            cout << (ACTION[i][c] == "" ? "-" : ACTION[i][c]) << "\t";

        cout << endl;
    }

    cout << "\nGOTO TABLE\nState\t";

    for (char c : nt)
        if (c != aug) cout << c << "\t";

    cout << endl;

    for (int i = 0; i < states.size(); i++) {
        cout << i << "\t";

        for (char c : nt)
            if (c != aug)
                cout << (GOTO_TABLE[i][c] == -1 ?
                    "-" : to_string(GOTO_TABLE[i][c])) << "\t";

        cout << endl;
    }
}

// Parse input
void parseString(string s) {
    for (char c : s)
        if (find(t.begin(), t.end(), c) == t.end() || c == '$') {
            cout << "\nInvalid input.\n";
            return;
        }

    s += '$';

    vector<int> st = {0};
    vector<char> symbols;
    int pos = 0;

    cout << "\nPARSING STEPS\n";
    cout << "Stack\t\tInput\t\tAction\n";

    while (true) {
        int state = st.back();
        char c = s[pos];

        string stack = "0";
        for (int i = 0; i < symbols.size(); i++)
            stack += " " + string(1, symbols[i]) + " " +
                     to_string(st[i + 1]);

        cout << stack << "\t\t" << s.substr(pos) << "\t\t";

        string a = ACTION[state][c];

        if (a == "") {
            cout << "ERROR\nString REJECTED.\n";
            return;
        }

        cout << a << endl;

        if (a == "acc") {
            cout << "\nString ACCEPTED.\n";
            return;
        }

        if (a[0] == 's') {
            symbols.push_back(c);
            st.push_back(stoi(a.substr(1)));
            pos++;
        }
        else {
            int p = stoi(a.substr(1));

            for (int i = 0; i < rhs[p].size(); i++) {
                if (symbols.empty()) {
                    cout << "String REJECTED.\n";
                    return;
                }
                symbols.pop_back();
                st.pop_back();
            }

            int next = GOTO_TABLE[st.back()][lhs[p]];

            if (next == -1) {
                cout << "String REJECTED.\n";
                return;
            }

            symbols.push_back(lhs[p]);
            st.push_back(next);
        }
    }
}

int main() {
    cout << "Enter number of productions: ";
    cin >> n;

    cout << "Enter productions (Example: S CC):\n";

    for (int i = 0; i < n; i++) {
        char l;
        string r;
        cin >> l >> r;

        lhs.push_back(l);
        rhs.push_back(r == "#" ? "" : r);

        if (!isNT(l)) nt.push_back(l);
    }

    start = lhs[0];

    for (int i = 0; i < n; i++)
        for (char c : rhs[i])
            if (!isNT(c) &&
                find(t.begin(), t.end(), c) == t.end())
                t.push_back(c);

    t.push_back('$');

    aug = 'Z';
    while (isNT(aug)) aug--;

    lhs.insert(lhs.begin(), aug);
    rhs.insert(rhs.begin(), string(1, start));
    nt.push_back(aug);
    n++;

    findFirst();
    constructStates();
    displayStates();

    constructTables();

    if (conflict) {
        cout << "\nGrammar has LR(1) conflicts.\n";
        return 0;
    }

    displayTables();

    string input;
    cout << "\nEnter input string: ";
    cin >> input;

    parseString(input);

    return 0;
}

