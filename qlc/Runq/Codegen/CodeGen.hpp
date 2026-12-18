#pragma once

#include <map>

#include "../Parser/Ast.hpp"
#include "../../Project/Project.hpp"
#include "LlvmWrap.hpp"

class CodeGen {
private:
    struct VarEntry {
        bool isMutable;
        llvm::Value* value;
        llvm::Type* type;
    };

    std::map<std::string, VarEntry> symbolTable;

    LlvmWrap llvm;
    llvm::Function* currentFunction = nullptr;

    void declareFunction(Runq::FuncNode* node);
    llvm::Value* compileFunction(Runq::FuncNode* node);
    llvm::Value* compileExternFunction(Runq::ExternFuncNode* node);
    llvm::Value* compileExpression(Runq::Node* node);
    llvm::Value* compileReturn(Runq::ReturnNode* node);
    llvm::Value* compileVarDeclare(Runq::VarDeclareNode* node);
    llvm::Value* compileVarLoad(Runq::VarLoadNode* node);
    llvm::Value* compileVarMod(Runq::VarModNode* node);
    llvm::Value* compileFuncLoad(Runq::FuncLoadNode* node);
    llvm::Value* compileIf(Runq::IfNode* node);
    llvm::Value* compileWhile(Runq::WhileNode* node);

public:
    std::vector<std::string> cList;
    std::vector<std::string> libList;

    CodeGen();
    void compile(Runq::Ast& ast, bool generateCompiledFiles, bool printIr, bool isLibrary, bool emitAsm, std::string outputLocation);
};