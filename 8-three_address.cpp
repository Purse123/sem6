// Lab 8: Three-address code (quadruples) for arithmetic assignments
// Supports + - * / and parentheses, e.g.  x = (a + b) * c - d / 2
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string s;                       // expression being parsed
size_t pos = 0;
int tempCount = 0;
vector<vector<string>> quads;   // each quad = {op, arg1, arg2, result}

char peek() {
    while (pos < s.size() && isspace(s[pos])) pos++;
    return pos < s.size() ? s[pos] : '\0';
}

string newTemp() { return "t" + to_string(++tempCount); }

string expr();

string factor() {
    if (peek() == '(') {
        pos++;
        string r = expr();
        peek();
        pos++;  // skip ')'
        return r;
    }
    string name;
    peek();
    while (pos < s.size() && (isalnum(s[pos]) || s[pos] == '_')) name += s[pos++];
    return name;
}

string term() {
    string left = factor();
    while (peek() == '*' || peek() == '/') {
        string op(1, s[pos++]);
        string right = factor();
        string t = newTemp();
        quads.push_back({op, left, right, t});
        left = t;
    }
    return left;
}

string expr() {
    string left = term();
    while (peek() == '+' || peek() == '-') {
        string op(1, s[pos++]);
        string right = term();
        string t = newTemp();
        quads.push_back({op, left, right, t});
        left = t;
    }
    return left;
}

void generate(string stmt) {
    size_t eq = stmt.find('=');
    string target = stmt.substr(0, eq);
    while (!target.empty() && target.back() == ' ') target.pop_back();
    s = stmt.substr(eq + 1);
    pos = 0;
    tempCount = 0;
    quads.clear();

    string result = expr();
    quads.push_back({"=", result, "-", target});

    cout << "\n" << stmt << "\nThree-address code:\n";
    for (auto& q : quads) {
        if (q[0] == "=") cout << "  " << q[3] << " = " << q[1] << "\n";
        else cout << "  " << q[3] << " = " << q[1] << " " << q[0] << " " << q[2] << "\n";
    }
    cout << "Quadruples (op, arg1, arg2, result):\n";
    for (auto& q : quads) cout << "  " << q[0] << "\t" << q[1] << "\t" << q[2] << "\t" << q[3] << "\n";
}

int main() {
    generate("a = b + c * d");
    generate("x = (a + b) * (c - d) / e");
    return 0;
}
