// Lab 10: Target code generation for a simple register machine
// Machine instructions:  LD R,x   ST x,R   ADD/SUB/MUL/DIV R1,R2   (R1 = R1 op R2)
// Every three-address line "x = a op b" becomes: LD R0,a  LD R1,b  OP R0,R1  ST x,R0
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

string opName(string op) {
    if (op == "+") return "ADD";
    if (op == "-") return "SUB";
    if (op == "*") return "MUL";
    return "DIV";
}

// numbers are loaded as immediates (#5), variables from memory
string operand(string x) { return isdigit(x[0]) ? "#" + x : x; }

void generate(string line) {
    istringstream in(line);
    string dst, eq, a, op, b;
    in >> dst >> eq >> a >> op >> b;   // op and b stay empty for "x = a"

    cout << "; " << line << "\n";
    cout << "LD  R0, " << operand(a) << "\n";
    if (op != "") {
        cout << "LD  R1, " << operand(b) << "\n";
        cout << opName(op) << " R0, R1\n";
    }
    cout << "ST  " << dst << ", R0\n";
}

int main() {
    vector<string> code = {
        "t1 = a * b",
        "t2 = c + 5",
        "t3 = t1 - t2",
        "x = t3",
    };
    for (string line : code) generate(line);
    return 0;
}
