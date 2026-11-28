// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include <iostream>

Recorder::~Recorder(){
  clear();
}

  void Recorder::add(int line, Statement* stmt){
    auto it = statements.find(line);
    if (it != statements.end()){
      delete it->second;
      it->second = stmt;
    }
    else{
      statements.insert({line, stmt});
    }
  }
  void Recorder::remove(int line){
    auto it = statements.find(line);
    if (it != statements.end()){
      delete it->second;
      statements.erase(it);
    }
  }
  const Statement* Recorder::get(int line) const noexcept{
    auto it = statements.find(line);
    if (it == statements.end()) {
      return nullptr;
    }
    return it->second;
  }
  bool Recorder::hasLine(int line) const noexcept{
    return (statements.find(line) != statements.end());
  }
  void Recorder::clear() noexcept{
    for (auto it = statements.begin(); it != statements.end(); it++){
      delete it->second;
    }
    statements.clear();
  }
  void Recorder::printLines() const{
    for (auto it = statements.begin(); it != statements.end(); it++){
        std::cout << it->second->text() << '\n';
    }
  }
  int Recorder::nextLine(int line) const noexcept{
    auto it = statements.upper_bound(line);
    if (it == statements.end()){
        return -1;
    }
    return it->first; 
  }


