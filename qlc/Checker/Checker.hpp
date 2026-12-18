#pragma once

#include <map>
#include "../Runq/Parser/Ast.hpp"

class Checker {
public:
    struct FnEntry {
        int paramCount;
    };

    std::map<std::string, FnEntry> signatures;

    void addFnEntry(Runq::FuncNode * node);
    void addExternFnEntry(Runq::ExternFuncNode * node);

    void validateCall(Runq::FuncLoadNode * node);
    void visit(Runq::Node * node);

    void check(Runq::Ast& ast);
};