#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
 public:
  explicit Statement(std::string source);
  virtual ~Statement() = default;

  virtual void execute(VarState& state, Program& program) const = 0;

  const std::string& text() const noexcept;

 private:
  std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
class GotoStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class LetStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class InputStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class PrintStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class IfStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class RemStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;
class EndStatement:public Statement{
 public:
  void execute(VarState& state, Program& program);
} ;