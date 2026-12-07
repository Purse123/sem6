// Lab 3: Recursive Descent Parser
// Grammar:  S -> a A b
//           A -> a | epsilon
#include <iostream>
#include <string>
using namespace std;

string input;
int pos = 0;

char look() { return pos < (int)input.size() ? input[pos] : '$'; }

bool match(char c) {
    if (look() == c) { pos++; return true; }
    return false;
}

bool A() {
    if (look() == 'a') return match('a');  // A -> a
    return true;                           // A -> epsilon
}

bool S() { return match('a') && A() && match('b'); }

int main() {
    string tests[] = {"ab", "aab", "aaab", "b", "abb"};
    for (string t : tests) {
        input = t;
        pos = 0;
        bool ok = S() && pos == (int)input.size();
        cout << t << " -> " << (ok ? "accepted" : "rejected") << "\n";
    }
    return 0;
}
