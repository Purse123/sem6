// Lab 6: closure, goto and canonical collection of LR(0) items
// Grammar (Z is the augmented start symbol):
//   0: Z -> S    1: S -> AB    2: A -> a    3: B -> b
#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

const int N = 4;
string lhs = "ZSAB";
string rhs[N] = {"S", "AB", "a", "b"};
typedef set<pair<int, int>> Items;  // (production number, dot position)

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

void printItems(Items I) {
    for (auto item : I) {
        string r = rhs[item.first];
        r.insert(item.second, ".");
        cout << "   " << lhs[item.first] << " -> " << r << "\n";
    }
}

int main() {
    vector<Items> C;
    C.push_back(closure({{0, 0}}));
    string symbols = "SABab";

    for (int i = 0; i < (int)C.size(); i++) {
        for (char X : symbols) {
            Items J = gotoSet(C[i], X);
            if (J.empty()) continue;
            int j = -1;
            for (int k = 0; k < (int)C.size(); k++)
                if (C[k] == J) j = k;
            if (j == -1) { C.push_back(J); j = C.size() - 1; }
            cout << "goto(I" << i << ", " << X << ") = I" << j << "\n";
        }
    }
    cout << "\nCanonical collection:\n";
    for (int i = 0; i < (int)C.size(); i++) {
        cout << "I" << i << ":\n";
        printItems(C[i]);
    }
    return 0;
}
