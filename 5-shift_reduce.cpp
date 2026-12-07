// Lab 5: Shift-Reduce Parsing
// Grammar: E -> E+E | E*E | (E) | a      ('*' has higher precedence than '+')
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

void parse(string in) {
    string stack = "";
    int i = 0;
    cout << "\nInput: " << in << "\n";
    cout << left << setw(12) << "STACK" << setw(12) << "INPUT" << "ACTION\n";
    while (true) {
        char next = i < (int)in.size() ? in[i] : '$';
        int n = stack.size();
        string action;

        if (stack == "E" && next == '$') {
            action = "accept";
        } else if (n >= 1 && stack[n - 1] == 'a') {
            stack[n - 1] = 'E';
            action = "reduce E -> a";
        } else if (n >= 3 && stack.substr(n - 3) == "(E)") {
            stack.replace(n - 3, 3, "E");
            action = "reduce E -> (E)";
        } else if (n >= 3 && stack[n - 3] == 'E' && stack[n - 1] == 'E' &&
                   (stack[n - 2] == '+' || stack[n - 2] == '*') &&
                   !(stack[n - 2] == '+' && next == '*')) {  // wait for '*' before reducing '+'
            action = string("reduce E -> E") + stack[n - 2] + "E";
            stack.replace(n - 3, 3, "E");
        } else if (i < (int)in.size()) {
            action = string("shift ") + next;
            stack += next;
            i++;
        } else {
            cout << setw(12) << stack << setw(12) << "$" << "error\n";
            return;
        }
        // (printed after the action, so the stack shown is the new one)
        cout << setw(12) << stack << setw(12) << in.substr(i) + "$" << action << "\n";
        if (action == "accept") return;
    }
}

int main() {
    parse("a+a*a");
    parse("(a+a)*a");
    parse("a+");
    return 0;
}
