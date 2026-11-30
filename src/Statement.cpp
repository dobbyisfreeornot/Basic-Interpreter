#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.

  void GotoStatement::execute(VarState& state, Program& program) const {
    program.changePC(togo);
  }

  void LetStatement::execute(VarState& state, Program& program) const {
    int value = exp->evaluate(state);
    state.setValue(name, value);
  }

  void InputStatement::execute(VarState& state, Program& program) const{
    while (true) {
      std::cout << ' ' << "?" << ' ' << std::flush;
      std::string input;
      if (!std::getline(std::cin, input)){
        return;
      }
      std::istringstream iss(input);
      int value;
      char extra;
      if (iss >> value && !(iss >> extra)){
        state.setValue(name, value);
        return;
      }
      std::cout << "INVALID NUMBER\n";
    }
  }
 

  void PrintStatement::execute(VarState& state, Program& program) const{
    int value = exp->evaluate(state);
    std::cout << value << '\n';
  }

  void IfStatement::execute(VarState& state, Program& program) const{
    int valuel = expl->evaluate(state);
    int valuer = expr->evaluate(state);
    bool ans;
    switch (op){
        case '<':
          ans = (valuel < valuer);
          break;
        case '>':
          ans = (valuel > valuer);
          break;
        case '=':
          ans = (valuel == valuer);
          break;
        default:
          throw BasicError("SYNTAX ERROR");
    }
    if (ans){
        program.changePC(togo);
    } 
    return; 
  } 

  void RemStatement::execute(VarState& state, Program& program) const {
    return;
  }
 
  void EndStatement::execute(VarState& state, Program& program) const {
    program.programEnd();
  }

  GotoStatement::GotoStatement(std::string source_, int togo) 
  : Statement(std::move(source_)), togo(togo){};

  LetStatement::LetStatement(std::string source_, std::string name, Expression* exp)
  : Statement(std::move(source_)), name(std::move(name)), exp(exp) {}
  
  InputStatement::InputStatement(std::string source_, std::string name)
  : Statement(std::move(source_)), name(std::move(name)) {}

  PrintStatement::PrintStatement(std::string source_, Expression* exp)
  : Statement(std::move(source_)), exp(exp) {}
  
  IfStatement::IfStatement(std::string source_, Expression* expl, char op, Expression* expr, int togo)
  : Statement(std::move(source_)), expl(expl), op(op), expr(expr), togo(togo) {}
  
  RemStatement::RemStatement(std::string source_, std::string info)
  : Statement(std::move(source_)), info(std::move(info)) {}
 
  EndStatement::EndStatement(std::string source_)
  : Statement(std::move(source_)) {}
  
  LetStatement::~LetStatement(){
    delete exp;
  }

  IfStatement::~IfStatement(){
    delete expl;
    delete expr;
  }

  PrintStatement::~PrintStatement(){
    delete exp;
  }


  IndentStatement::IndentStatement(std::string source_)
  : Statement(std::move(source_)) {}
  void IndentStatement::execute(VarState& state, Program& program) const {
    state.enterScope();
  }

  DedentStatement::DedentStatement(std::string source_)
    : Statement(std::move(source_)) {}
  void DedentStatement::execute(VarState& state, Program& program) const {
    state.exitScope();
  }