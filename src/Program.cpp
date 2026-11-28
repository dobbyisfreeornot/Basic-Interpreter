// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
  Program::Program(){
    programCounter_ = 0;
    programEnd_ = false;
  }

  void Program::addStmt(int line, Statement* stmt){
    recorder_.add(line, *stmt);
  }
  void Program::removeStmt(int line){
    recorder_.remove(line)
  }
  void Program::run(){
    programEnd_ = false;
    programCounter = recorder_nextLine(0);
    while (programCounter_ != -1 && !programEnd_){
        int cur = programCounter;
        programCounter_ = recorder_.nextline(currentLine);
        Statement* stmt = recorder_.get(cur);
        if (stmt != nullptr){
            execute(stmt);
        }
        programCounter_ = recorder_.nextline(currentLine);
    }
    resetAfterRun();
  }
  void Program::list() const{
    recorder_.printLines();
  }
  void Program::clear(){
    recorder_.clear();
    vars.clear();
  }

  void Program::execute(Statement* stmt){
    stmt->execute(vars_, *this);
  }


  int Program::getPC() const noexcept{
    return programCounter_;
  }
  void Program::changePC(int line){
    programCounter = line;
  }
  void Program::programEnd(){
    programEnd_ = true;
  }

  void Program::resetAfterRun() noexcept{
    programEnd_ = false;
    clear();
    programCounter = 0;
  }
