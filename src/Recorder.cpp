// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"

  void Recorder::add(int line, Statement* stmt){
    if (statements.find(line) != statements.end()){
      statements[line] = stmt;
      return;
    }
    statements.insert({line, stmt});
  }
  void Recorder::remove(int line){
    statements.erase(line);
  }
  const Statement* Recorder::get(int line) const {
    return statements[line];
  }
  bool Recorder::hasLine(int line) const {
    return (statements.find(line) != statements.end());
  }
  void Recorder::clear() {
    statements.clear();
  }
  void Recorder::printLines() const{
    for (auto it = statements.begin(); it != statements.end(); it++){
        cout << it->second->source_ << '\n';
    }
  }
  int Recorder::nextLine(int line) const noexcept{
    auto it = statements.upper_bound(line);
    if (it == statements.end()){
        return -1;
    }
    return it->first; 
  }


