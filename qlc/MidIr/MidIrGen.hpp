#pragma once

#include <map>
#include "Asl.hpp"
#include "../Parser/Ast.hpp"

class MidIrGen {
    std::vector<std::unique_ptr<AslNode>> flattenBody(std::vector<std::unique_ptr<AstNode>> body);

    ExternFuncAslNode flattenExternFn(ExternFuncAstNode * node);
    FuncAslNode flattenFn(FuncAstNode * node);
public:
    Asl asl;

    void flattenAst(Ast ast);
};