#include "VarState.hpp"

#include <algorithm>

#include "utils/Error.hpp"

void VarState::setValue(const std::string& name, int value) {
  scopes_.back()[name] = value;
}

int VarState::getValue(const std::string& name) const {
  for (auto it = scopes_.end() - 1; it >= scopes_.begin(); it--){
    auto found = it->find(name);
    if (found != it->end()) {
      return found->second;
    }
  }
  throw BasicError("VARIABLE NOT DEFINED");
}

void VarState::clear() { 
  scopes_.clear();
  scopes_.emplace_back();
}

void VarState::enterScope() {
  scopes_.emplace_back();
}
void VarState::exitScope() {
  if (scopes_.size() <= 1){
    throw BasicError("SCOPE UNDERFLOW");
  }
  scopes_.pop_back();
}

VarState::VarState() {
  scopes_.emplace_back();
}