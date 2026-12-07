#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <cctype>

enum class TokenType {
  KEYWORD,
  IDENTIFIER,
  CONSTANT,
  STRING,
  OPERATOR,
  COMMENT,
  WHITESPACE,
  PUNCTUATION,
  UNKNOWN,
  END_OF_FILE
};

// std::string getTypeName() {
//   switch(type) {
//   case TokenType::KEYWORD:		 return "KEYWORD";
//   case TokenType::IDENTIFIER:   	 return "IDENTIFIER";
//   case TokenType::CONSTANT:	         return "CONSTANT";
//   case TokenType::STRING:		 return "STRING";
//   case TokenType::OPERATOR:	         return "OPERATOR";
//   case TokenType::COMMENT:		 return "COMMENT";
//   case TokenType::WHITESPACE:           return "WHITESPACE";
//   case TokenType::PUNCTUATION:          return "PUNCTUATION";
//   case TokenType::EOF:	                 return "END_OF_FILE";
//   default:             	                 return "UNKOWN";
//   }
// }
const std::unordered_map<TokenType, std::string> TOKEN_NAMES = {
  {TokenType::KEYWORD, "KEYWORD"},
  {TokenType::IDENTIFIER, "IDENTIFIER"},
  {TokenType::CONSTANT, "CONSTANT"},
  {TokenType::STRING, "STRING"},
  {TokenType::OPERATOR, "OPERATOR"},
  {TokenType::PUNCTUATION, "PUNCTUATION"},
  {TokenType::COMMENT, "COMMENT"},
  {TokenType::WHITESPACE, "WHITESPACE"},
  {TokenType::UNKNOWN, "UNKNOWN"},
  {TokenType::END_OF_FILE, "END_OF_FILE"}
};

struct Token {
  TokenType type_;
  std::string lexeme_;

  // constructor
  Token(TokenType t = TokenType::UNKNOWN, std::string lex = "")
    : type_(t), lexeme_(std::move(lex)) {}

  std::string getTypeName() {
    auto res_iter = TOKEN_NAMES.find(type_);
    // if key not found
    if (res_iter != TOKEN_NAMES.end()) return res_iter->second;
    else return "Unkown token";
  }
};

class LexicalAnalyzer {
private:
  std::string source_;
  size_t position_;

  // keywords
  std::unordered_set<std::string> keywords_ = {
    "auto", "break", "case", "char", "class", "const", "constexpr",
    "default", "delete", "do", "double", "else", "enum", "extern",
    "false", "float", "for", "goto", "if", "inline", "int", "long",
    "namespace", "new", "nullptr", "operator", "private", "protected",
    "public", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "template", "this", "throw", "true",
    "try", "typedef", "typename", "unsigned", "using", "virtual",
    "void", "volatile", "while"
  };

  // operators
  std::unordered_map<std::string, size_t> operators_ = {
    {"+", 1}, {"-", 1}, {"*", 1}, {"/", 1}, {"%", 1}, {"=", 1},
    {"<", 1}, {">", 1}, {"!", 1}, {"&", 1}, {"|", 1}, {"^", 1},
    {"~", 1}, {"?", 1},
    {"==", 2}, {"!=", 2}, {"<=", 2}, {">=", 2}, {"&&", 2}, {"||", 2},
    {"++", 2}, {"--", 2}, {"<<", 2}, {">>", 2}, {"+=", 2}, {"-=", 2},
    {"*=", 2}, {"/=", 2}, {"%=", 2}, {"&=", 2}, {"|=", 2}, {"^=", 2},
    {"->", 2}, {"::", 2}, {"...", 3}
  };

  // punctuation and brackets
  std::unordered_set<char> punctuation_ = {
    '{', '}', '(', ')', '[', ']', ',', ';', ':'
  };

  // #########################################
  //            HELPER METHODS
  // #########################################
  // USAGE: nextToken()
  char peek_(size_t offset = 0) {
    size_t idx = position_ + offset;
    return idx < source_.size() ? source_[idx] : '\0';
  }
  
  // USAGE: nextToken()
  char advance_() { return source_[position_++]; }
  
  // USAGE: nextToken()
  bool isAtEnd_() { return position_ >= source_.size(); }
  
  // USAGE: nextToken()
  bool isIdentStart_(char c) {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
  }

  bool isIdentPart_(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
  }
  
public:
  LexicalAnalyzer() : position_(0) {}

  bool loadFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
      std::cerr << "Error: Could not open file: " << filename << "\n";
      return false;
    }

    std::stringstream ss;
    // read file
    if (file.is_open()) {
      ss << file.rdbuf();
      file.close();

      // storing
      source_ = ss.str();
      position_ = 0;
      return true;
    }
    else return false;
  }

  // #########################################
  //            SCANNER METHODS
  // #########################################
  Token scanWhitespace() {
    std::string lex;
    while (!isAtEnd_() && std::isspace(static_cast<unsigned char>(peek_())))
      lex += advance_();

    return {TokenType::WHITESPACE, lex};
  }

  Token scanComment() {
    std::string lex;

    // single line comment
    if (peek_() == '/' && peek_(1) == '/') {
      while (!isAtEnd_() && peek_() != '\n')
	lex += advance_();
    }
    else {
      // pop '/' and '*'
      lex += advance_();
      lex += advance_();

      while (!isAtEnd_() && !(peek_() == '*' && peek_(1) == '/'))
	lex += advance_();

      // pop '*' and '/'
      if (!isAtEnd_()) { lex += advance_(); lex += advance_(); }
    }

    return {TokenType::COMMENT, lex};
  }

  Token scanString() {
    char quote_temp = advance_();

    std::string lex(1, quote_temp);
    while (!isAtEnd_() && peek_() != quote_temp) {
      // blackslash handler
      if (peek_() == '\\' && peek_(1) != '\0') {
	lex += advance_();
	lex += advance_();
      } else {
	lex += advance_();
      }
    }

    if (!isAtEnd_()) lex += advance_();
    return { TokenType::STRING, lex };
  }

  // [TODO] complete hex, exponent
  // USAGE: tokenizeAll()
  Token scanNumber() {
    std::string lex;

    while (std::isdigit(static_cast<unsigned char>(peek_())))
      lex += advance_();
    
    // [TODO] hex literal
    // if (peek_() == '0' && (peek_(1) == 'x' || peek_(1) == 'X')) {}
    
    // fractional part
    if (peek_() == '.' &&
	std::isdigit(static_cast<unsigned char>(peek_(1)))) {
      lex += advance_();

      while (std::isdigit(static_cast<unsigned char>(peek_())))
	lex += advance_();
    }

    // [TODO] exponent
    // if (peek_() == 'e' || peek_() == 'E') {}

    // suffix (f, F, u, U, l, L)
    while (std::isalpha(static_cast<unsigned char>(peek_())))
      lex += advance_();

    return { TokenType::CONSTANT, lex };
  }
  
  // USAGE: tokenizeAll()
  Token scanIdentifier() {
    std::string lex;
    while (isIdentPart_(peek_())) lex += advance_();

    TokenType type = keywords_.count(lex)
      ? TokenType::KEYWORD : TokenType::IDENTIFIER;

    return { type, lex };
  }
  
  // USAGE: tokenizeAll()
  Token scanOperator() {
    // maxLen for finding longest length operator from list upto 3 char
    size_t maxLen = std::min<size_t>(3, source_.size() - position_);
    
    for (size_t len = maxLen; len >= 1; --len) {
      std::string candidate = source_.substr(position_, len);

      auto it = operators_.find(candidate);
      if (it != operators_.end()) {
	for (size_t i = 0; i < len; ++i) advance_();
	return { TokenType::OPERATOR, candidate };
      }
    }

    return { TokenType::UNKNOWN, std::string(1, advance_()) };
  }
  
  // USAGE: tokenizeAll()
  Token nextToken() {
    if (isAtEnd_()) {
      return { TokenType::END_OF_FILE, "" };
    }

    char c = peek_();

    if (std::isspace(static_cast<unsigned char>(c)))
      return scanWhitespace();
    if (c == '/' && (peek_(1) == '/' || peek_(1) == '*'))
      return scanComment();
    if (c == '"' || c == '\'')
      return scanString();
    if (std::isdigit(static_cast<unsigned char>(c)))
      return scanNumber();
    if (isIdentStart_(c))
      return scanIdentifier();
    if (punctuation_.count(c))
      return {TokenType::PUNCTUATION, std::string(1, advance_())};

    return scanOperator();
  }
  
  std::vector<Token> tokenizeAll() {
    std::vector<Token> tokens;
    Token tkn;

    // do while work best
    do {
      tkn = nextToken();
      tokens.push_back(tkn);
     } while (tkn.type_ != TokenType::END_OF_FILE);

    return tokens;
  }
};

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <source_file>\n";
    return 1;
  }

  LexicalAnalyzer lexer;
  // parsing from file
  if (!lexer.loadFromFile(argv[1])) return -1;
  std::vector<Token> tokens = lexer.tokenizeAll();

  // tokens by category
  std::unordered_map<TokenType, std::vector<Token>> group;
  
  for (auto& tok: tokens) {
    if (tok.type_ == TokenType::END_OF_FILE ||
	tok.type_ == TokenType::WHITESPACE ||
	tok.type_ == TokenType::COMMENT)
      continue;

    group[tok.type_].push_back(tok);
  }

  const std::vector<TokenType> print_seq = {
    TokenType::KEYWORD,
    TokenType::IDENTIFIER,
    TokenType::CONSTANT,
    TokenType::STRING,
    TokenType::OPERATOR,
    TokenType::PUNCTUATION,
    TokenType::COMMENT,
    TokenType::UNKNOWN
  };

  for (TokenType t : print_seq) {
    // pointer to key 't'
    std::unordered_map<TokenType, std::vector<Token>>::iterator it = group.find(t);
    if (it == group.end() || it->second.empty()) continue;

    // getting the first token from vector and printing its type name
    std::cout << it->second.front().getTypeName()
	      << " (" << it->second.size() << "):\n";

    for (auto& tok: it->second) {
      std::cout << "    " << tok.lexeme_ << std::endl;
    }
  }
  
  return 0;
}
