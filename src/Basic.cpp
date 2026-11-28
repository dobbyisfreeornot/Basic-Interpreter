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

      if (!token.empty()){
        switch (tokens.peek()->type){
        case TokenType::RUN:
          program.run();
          continue;
        case TokenType::LIST:
          program.list();
          continue;
        case TokenType::CLEAR:
          program.clear();
          continue;
        case TokenType::QUIT:
          return 0;
        case TokenType::HELP:
          std::cout << "pretend I've given help." << '\n';
          continue;
        default:
          continue;
        }
      }
      ParsedLine parsed = parser.parseLine(tokens, line);
      auto lineNumber = parsed.getLine();
      Statement* stmt = parsed.getStatement();
      if (parsed.getLine().has_value()){
        int lineNumber = parsed.getLine().value();
        if (stmt == nullptr){
          program.removeStmt(lineNumber);
        }
        else{
          program.addStmt(lineNumber, parsed.fetchStatement());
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