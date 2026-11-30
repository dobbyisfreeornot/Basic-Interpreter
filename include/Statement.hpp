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
  GotoStatement(std::string source_, int togo);
  void execute(VarState& state, Program& program) const override;
 private:
  int togo;
} ;
class LetStatement:public Statement{
 public:
  ~LetStatement();
  LetStatement(std::string source_, std::string name, Expression* exp);
  void execute(VarState& state, Program& program) const override;
 private:
  std::string name;
  Expression* exp;
} ;
class InputStatement:public Statement{
 public:
  InputStatement(std::string source_, std::string name);
  void execute(VarState& state, Program& program) const override;
 private:
  std::string name;
} ;
class PrintStatement:public Statement{
 public:
  ~PrintStatement();
  PrintStatement(std::string source_, Expression* exp);
  void execute(VarState& state, Program& program) const override;
 private:
  Expression* exp;
} ;
class IfStatement:public Statement{
 public:
  ~IfStatement();
  IfStatement(std::string source_, Expression* expl, char op, Expression* expr, int togo);
  void execute(VarState& state, Program& program) const override;
 private:
  Expression* expl;
  char op;
  Expression* expr;
  int togo;
} ;
class RemStatement:public Statement{
 public:
  RemStatement(std::string source_, std::string info);
  void execute(VarState& state, Program& program) const override;
 private:
  std::string info;
} ;
class EndStatement:public Statement{
 public:
  EndStatement(std::string source_);
  void execute(VarState& state, Program& program) const override;
} ;
class IndentStatement : public Statement {
 public:
  IndentStatement(std::string source_);
  void execute(VarState& state, Program& program) const override; 
} ;
class DedentStatement : public Statement {
 public:
  DedentStatement(std::string source_);
  void execute(VarState& state, Program& program) const override; 
} ;