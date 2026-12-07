// Lab 9: Code optimization on three-address code
// Constant folding, common sub-expression elimination, copy propagation, dead code elimination.
// Each line is {dst, arg1, op, arg2}; op is "" for a plain copy "dst = arg1".
// Names like t1, t2 are temporaries; other variables are used after the block.
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

typedef vector<string> Line;

bool isNum(const string& s) { return !s.empty() && isdigit(s[0]); }

string text(const Line& l) {
    return l[0] + " = " + l[1] + (l[2] == "" ? "" : " " + l[2] + " " + l[3]);
}

void print(const vector<Line>& code) {
    for (const Line& l : code) cout << "  " << text(l) << "\n";
}

// 2 * 3 -> 6, and remember variables that hold constants
void constantFolding(vector<Line>& code) {
    map<string, string> known;
    for (Line& l : code) {
        if (known.count(l[1])) l[1] = known[l[1]];
        if (l[2] != "" && known.count(l[3])) l[3] = known[l[3]];
        if (l[2] != "" && isNum(l[1]) && isNum(l[3])) {
            int x = stoi(l[1]), y = stoi(l[3]);
            bool ok = true;
            int r = 0;
            if (l[2] == "+") r = x + y;
            else if (l[2] == "-") r = x - y;
            else if (l[2] == "*") r = x * y;
            else if (l[2] == "/" && y != 0) r = x / y;
            else ok = false;
            if (ok) { l[1] = to_string(r); l[2] = ""; l[3] = ""; }
        }
        known.erase(l[0]);
        if (l[2] == "" && isNum(l[1])) known[l[0]] = l[1];
    }
}

// a + b computed twice -> reuse the first result
void commonSubexpression(vector<Line>& code) {
    for (int i = 0; i < (int)code.size(); i++) {
        if (code[i][2] == "") continue;
        for (int j = 0; j < i; j++) {
            Line& e = code[j];
            if (e[2] != code[i][2] || e[1] != code[i][1] || e[3] != code[i][3]) continue;
            if (e[0] == e[1] || e[0] == e[3]) continue;
            bool changed = false;  // was an operand or the result overwritten in between?
            for (int k = j + 1; k < i; k++)
                if (code[k][0] == e[1] || code[k][0] == e[3] || code[k][0] == e[0]) changed = true;
            if (!changed) { code[i] = {code[i][0], e[0], "", ""}; break; }
        }
    }
}

// t3 = t2 -> use t2 instead of t3 later
void copyPropagation(vector<Line>& code) {
    for (int i = 0; i < (int)code.size(); i++) {
        if (code[i][2] != "" || code[i][0][0] != 't' || isNum(code[i][1])) continue;
        for (int k = i + 1; k < (int)code.size(); k++) {
            if (code[k][1] == code[i][0]) code[k][1] = code[i][1];
            if (code[k][2] != "" && code[k][3] == code[i][0]) code[k][3] = code[i][1];
            if (code[k][0] == code[i][0] || code[k][0] == code[i][1]) break;
        }
    }
}

// remove temporaries that are never used
void deadCode(vector<Line>& code) {
    for (int i = code.size() - 1; i >= 0; i--) {
        if (code[i][0][0] != 't') continue;
        bool used = false;
        for (int k = i + 1; k < (int)code.size(); k++)
            if (code[k][1] == code[i][0] || (code[k][2] != "" && code[k][3] == code[i][0])) used = true;
        if (!used) code.erase(code.begin() + i);
    }
}

int main() {
    vector<Line> code = {
        {"t1", "2", "*", "3"},
        {"t2", "a", "+", "b"},
        {"t3", "a", "+", "b"},
        {"t4", "t2", "*", "t3"},
        {"x", "t1", "+", "4"},
        {"t6", "c", "-", "d"},
        {"z", "t4", "+", "x"},
    };
    cout << "Original:\n";
    print(code);
    constantFolding(code);
    cout << "\nAfter constant folding:\n";
    print(code);
    commonSubexpression(code);
    cout << "\nAfter common sub-expression elimination:\n";
    print(code);
    copyPropagation(code);
    cout << "\nAfter copy propagation:\n";
    print(code);
    deadCode(code);
    cout << "\nAfter dead code elimination:\n";
    print(code);
    return 0;
}
