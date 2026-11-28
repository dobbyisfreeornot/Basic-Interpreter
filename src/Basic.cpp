#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      TokenStream tokens = lexer.tokenize(line);
      switch (tokens.peek()->type){
        case TokenType::RUN:
          program.run();
          break;
        case TokenType::LIST:
          program.list();
          break;
        case TokenType::CLEAR:
          program.clear();
          break;
        case TokenType::QUIT:
          return 0;
        case TokenType::HELP:
          std::cout << "pretend I've given help." << '\n';
          break;
        default:
          break;
      }
      ParsedLine parsed = parser.parseLine(tokens, line);
      auto lineNumber = parsed.getLine();
      Statement* stmt = parsed.getStatement();
      if (lineNumber.has_value()){
        if (stmt == nullptr){
          program.removeStmt(std::optional<int> lineNumber);
        }
        else{
          program.addStmt(std::optional<int> lineNumber, stmt);
        }
      }
      else{
        program.execute(stmt);
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}