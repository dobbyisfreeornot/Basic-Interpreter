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
    int x;
    std::cin >> x;
    state.setValue(name, x);
  }
 

  void PrintStatement::execute(VarState& state, Program& program) const{
    int value = exp->evaluate(state);
    std::cout << value;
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

  void RemStatement::execute(VarState& state, Program& program){
    return;
  }
 
  void EndStatement::execute(VarState& state, Program& program){
    program.programEnd();
  }