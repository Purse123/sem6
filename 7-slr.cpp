// Lab 7: SLR parsing table and parsing
// Grammar (Z = augmented start):  0: Z->E   1: E->E+T   2: E->T   3: T->i
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

const int N = 4;
string lhs = "ZEET";
string rhs[N] = {"E", "E+T", "T", "i"};
typedef set<pair<int, int>> Items;

map<char, set<char>> follow;
vector<Items> states;
map<pair<int, char>, int> go;           // transitions between states
map<pair<int, char>, string> action;    // s3 = shift 3, r1 = reduce by 1, acc

Items closure(Items I) {
    for (int round = 0; round < 10; round++)
        for (auto item : Items(I)) {
            int p = item.first, dot = item.second;
            if (dot < (int)rhs[p].size() && isupper(rhs[p][dot]))
                for (int q = 0; q < N; q++)
                    if (lhs[q] == rhs[p][dot]) I.insert({q, 0});
        }
    return I;
}

Items gotoSet(Items I, char X) {
    Items J;
    for (auto item : I)
        if (item.second < (int)rhs[item.first].size() && rhs[item.first][item.second] == X)
            J.insert({item.first, item.second + 1});
    return closure(J);
}

void computeFollow() {  // (this grammar has no epsilon, so FIRST is simple)
    map<char, set<char>> first;
    for (int round = 0; round < 10; round++)
        for (int p = 0; p < N; p++) {
            char c = rhs[p][0];
            if (isupper(c)) first[lhs[p]].insert(first[c].begin(), first[c].end());
            else first[lhs[p]].insert(c);
        }
    follow['Z'].insert('$');
    for (int round = 0; round < 10; round++)
        for (int p = 0; p < N; p++)
            for (int k = 0; k < (int)rhs[p].size(); k++) {
                char B = rhs[p][k];
                if (!isupper(B)) continue;
                if (k + 1 == (int)rhs[p].size())
                    follow[B].insert(follow[lhs[p]].begin(), follow[lhs[p]].end());
                else if (isupper(rhs[p][k + 1]))
                    follow[B].insert(first[rhs[p][k + 1]].begin(), first[rhs[p][k + 1]].end());
                else
                    follow[B].insert(rhs[p][k + 1]);
            }
}

void buildStates() {
    states.push_back(closure({{0, 0}}));
    for (int i = 0; i < (int)states.size(); i++)
        for (char X : string("ETi+")) {
            Items J = gotoSet(states[i], X);
            if (J.empty()) continue;
            int j = -1;
            for (int k = 0; k < (int)states.size(); k++)
                if (states[k] == J) j = k;
            if (j == -1) { states.push_back(J); j = states.size() - 1; }
            go[{i, X}] = j;
        }
}

void buildTable() {
    for (int i = 0; i < (int)states.size(); i++)
        for (auto item : states[i]) {
            int p = item.first, dot = item.second;
            if (dot < (int)rhs[p].size()) {
                char X = rhs[p][dot];
                if (!isupper(X)) action[{i, X}] = "s" + to_string(go[{i, X}]);
            } else if (p == 0) {
                action[{i, '$'}] = "acc";
            } else {
                for (char f : follow[lhs[p]]) action[{i, f}] = "r" + to_string(p);
            }
        }
}

void printTable() {
    cout << "State\t i\t +\t $\t | E\t T\n";
    for (int i = 0; i < (int)states.size(); i++) {
        cout << i << "\t";
        for (char t : string("i+$")) cout << " " << action[{i, t}] << "\t";
        cout << "|";
        for (char nt : string("ET"))
            cout << " " << (go.count({i, nt}) ? to_string(go[{i, nt}]) : "") << "\t";
        cout << "\n";
    }
}

void parse(string in) {
    in += "$";
    vector<string> stack = {"0"};  // states and symbols alternate
    int pos = 0;
    cout << "\nParsing " << in << "\n";
    while (true) {
        int s = stoi(stack.back());
        char a = in[pos];
        string act = action[{s, a}];
        string st;
        for (string x : stack) st += x + " ";
        cout << left << setw(22) << st << setw(10) << in.substr(pos) << act << "\n";
        if (act == "") { cout << "error\n"; return; }
        if (act == "acc") { cout << "accepted\n"; return; }
        if (act[0] == 's') {
            stack.push_back(string(1, a));
            stack.push_back(act.substr(1));
            pos++;
        } else {
            int p = stoi(act.substr(1));
            for (int k = 0; k < 2 * (int)rhs[p].size(); k++) stack.pop_back();
            int t = stoi(stack.back());
            stack.push_back(string(1, lhs[p]));
            stack.push_back(to_string(go[{t, lhs[p]}]));
        }
    }
}

int main() {
    computeFollow();
    buildStates();
    buildTable();
    printTable();
    parse("i+i+i");
    parse("i+");
    return 0;
}
