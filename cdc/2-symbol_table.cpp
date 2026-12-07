#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Symbol {
  string name, type;
  int scope;
};

vector<Symbol> table;
int scope = 0;

void insertSymbol(string name, string type) {
  for (Symbol& s : table)
    if (s.name == name && s.scope == scope) {
      cout << "Error: " << name << " already declared in scope "
	   << scope << "\n";
      return;
    }
  
  table.push_back({name, type, scope});
  cout << "Inserted " << name << " (" << type << ") in scope "
       << scope << "\n";
}

void lookupSymbol(string name) {
  for (int i = table.size() - 1; i >= 0; i--)  // innermost scope first
    if (table[i].name == name) {
      cout << "Found " << name << ": type=" << table[i].type
	   << ", scope=" << table[i].scope << "\n";
      return;
    }
  cout << name << " not found\n";
}

void display() {
  cout << "NAME\tTYPE\tSCOPE\n";
  for (Symbol& s : table)
    cout << s.name << "\t" << s.type << "\t" << s.scope << "\n";
}

void enterScope() { scope++; }

void exitScope() {
  while (!table.empty() && table.back().scope == scope)
    table.pop_back();
  if (scope > 0) scope--;
}

int main() {
  insertSymbol("x", "int");
  insertSymbol("y", "float");
  insertSymbol("x", "char");   // error: duplicate
  enterScope();
  insertSymbol("x", "double"); // allowed: new scope
  insertSymbol("z", "int");
  lookupSymbol("x");
  lookupSymbol("w");
  display();
  exitScope();
  display();
  return 0;
}
