// Lab 4: FIRST, FOLLOW, LL(1) table and parsing
// One character per symbol: uppercase = non-terminal, '#' = epsilon
//   X = E', Y = T', i = id
//   E->TX  X->+TX|#  T->FY  Y->*FY|#  F->(E)|i
#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

const int N = 8;
string lhs = "EXXTYYFF";
string rhs[N] = {"TX", "+TX", "#", "FY", "*FY", "#", "(E)", "i"};
map<char, set<char>> first, follow;
map<pair<char, char>, int> table;

// FIRST of a string of symbols ('#' in the result means it can be empty)
set<char> firstOf(string s) {
    set<char> r;
    for (char c : s) {
        if (!isupper(c)) { r.insert(c); return r; }
        for (char x : first[c]) if (x != '#') r.insert(x);
        if (!first[c].count('#')) return r;
    }
    r.insert('#');
    return r;
}

void computeFirst() {
    for (int round = 0; round < 10; round++)
        for (int p = 0; p < N; p++)
            for (char x : firstOf(rhs[p])) first[lhs[p]].insert(x);
}

void computeFollow() {
    follow['E'].insert('$');
    for (int round = 0; round < 10; round++)
        for (int p = 0; p < N; p++)
            for (int k = 0; k < (int)rhs[p].size(); k++) {
                char B = rhs[p][k];
                if (!isupper(B)) continue;
                set<char> f = firstOf(rhs[p].substr(k + 1));
                for (char x : f) if (x != '#') follow[B].insert(x);
                if (f.count('#'))
                    for (char x : follow[lhs[p]]) follow[B].insert(x);
            }
}

void buildTable() {
    for (int p = 0; p < N; p++) {
        set<char> f = firstOf(rhs[p]);
        for (char t : f) if (t != '#') table[{lhs[p], t}] = p;
        if (f.count('#'))
            for (char t : follow[lhs[p]]) table[{lhs[p], t}] = p;
    }
}

void printSets(string name, map<char, set<char>>& m) {
    for (char A : string("EXTYF")) {
        cout << name << "(" << A << ") = { ";
        for (char x : m[A]) cout << x << " ";
        cout << "}\n";
    }
}

void parse(string in) {
    string stack = "$E";
    in += "$";
    int pos = 0;
    cout << "\nParsing " << in << "\n";
    while (true) {
        char top = stack.back(), a = in[pos];
        cout << stack << "\t\t" << in.substr(pos) << "\t\t";
        if (top == a) {
            if (top == '$') { cout << "accept\n"; return; }
            cout << "match " << a << "\n";
            stack.pop_back();
            pos++;
        } else if (isupper(top) && table.count({top, a})) {
            int p = table[{top, a}];
            cout << top << " -> " << rhs[p] << "\n";
            stack.pop_back();
            if (rhs[p] != "#")
                for (int k = rhs[p].size() - 1; k >= 0; k--) stack += rhs[p][k];
        } else {
            cout << "error\n";
            return;
        }
    }
}

int main() {
    computeFirst();
    computeFollow();
    buildTable();
    printSets("FIRST", first);
    printSets("FOLLOW", follow);
    cout << "\nParsing table:\n";
    for (auto& e : table)
        cout << "M[" << e.first.first << "," << e.first.second << "] = "
             << lhs[e.second] << " -> " << rhs[e.second] << "\n";
    parse("i+i*i");
    parse("i+*i");
    return 0;
}
