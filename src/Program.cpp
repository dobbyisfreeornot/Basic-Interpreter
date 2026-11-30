// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include <iostream>
#include "utils/Error.hpp"
  Program::Program(){
    programCounter_ = 0;
    programEnd_ = false;
  }

  void Program::addStmt(int line, Statement* stmt){
    recorder_.add(line, stmt);
  }
  void Program::removeStmt(int line){
    recorder_.remove(line);
  }
  void Program::run(){
    programEnd_ = false;
    programCounter_ = recorder_.nextLine(0);
      while (programCounter_ != -1 && !programEnd_){
        int cur = programCounter_;
        programCounter_ = recorder_.nextLine(cur);
        const Statement* stmt = recorder_.get(cur);
        if (stmt != nullptr){
            execute(stmt);
        }
      }
    resetAfterRun();
  }
  void Program::list() const{
    recorder_.printLines();
  }
  void Program::clear(){
    recorder_.clear();
    vars_.clear();
  }
  void Program::indent(){
    vars_.enterScope();
  }
  void Program::dedent(){
    vars_.exitScope();
  }
  void Program::execute(const Statement* stmt){
    stmt->execute(vars_, *this);
  }


  int Program::getPC() const noexcept{
    return programCounter_;
  }
  void Program::changePC(int line){
    if (recorder_.get(line) == nullptr){
      throw BasicError("LINE NUMBER ERROR");
    }
    programCounter_ = line;
  }
  void Program::programEnd(){
    programEnd_ = true;
  }

  void Program::resetAfterRun() noexcept{
    programEnd_ = false;
    programCounter_ = 0;
  }
