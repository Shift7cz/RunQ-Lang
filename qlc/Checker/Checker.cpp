#include "Checker.hpp"
#include "Logger.hpp"

void Checker::addFnEntry(Runq::FuncNode * node) {
    signatures[node->identifier] = FnEntry(node->args.size());
}

void Checker::addExternFnEntry(Runq::ExternFuncNode *node) {
    signatures[node->identifier] = FnEntry(node->args.size());
}

void Checker::validateCall(Runq::FuncLoadNode *node) {
    auto& entry = signatures[std::string(node->identifier)];
    if (entry.paramCount != node->args.size()) {
        Log::error("Error: Argument count mismatch in function call of " + node->identifier, 0, 0, "-"); // todo: nodes have line numbering or something
    }
}

void Checker::visit(Runq::Node* node) {
    if (!node) return;

    if (node->type == Runq::NodeType::FuncLoad) {
        validateCall(static_cast<Runq::FuncLoadNode*>(node));
        // still need to recurse into its args below
    }

    switch (node->type) {
        case Runq::NodeType::Func: {
            auto f = static_cast<Runq::FuncNode*>(node);
            for (auto& stmt : f->body) visit(stmt.get());
            break;
        }
        case Runq::NodeType::Return: {
            auto r = static_cast<Runq::ReturnNode*>(node);
            visit(r->body.get());
            break;
        }
        case Runq::NodeType::If: {
            auto i = static_cast<Runq::IfNode*>(node);
            visit(i->condition.get());
            for (auto& s : i->ifBody) visit(s.get());
            for (auto& s : i->elseBody) visit(s.get());
            break;
        }
        case Runq::NodeType::While: {
            auto i = static_cast<Runq::WhileNode*>(node);
            visit(i->condition.get());
            for (auto& s : i->body) visit(s.get());
            break;
        }
        case Runq::NodeType::VarDeclare: {
            auto i = static_cast<Runq::VarDeclareNode*>(node);
            visit(i->body.get());
            break;
        }
        case Runq::NodeType::FuncLoad: {
            auto fl = static_cast<Runq::FuncLoadNode*>(node);
            for (auto& arg : fl->args) visit(arg.get());
            break;
        }
        case Runq::NodeType::VarMod: {
            auto i = static_cast<Runq::VarModNode*>(node);
            visit(i->body.get());
            break;
        }
        case Runq::NodeType::MathOperator: {
            auto i = static_cast<Runq::MathOperatorNode*>(node);
            visit(i->operand1.get());
            visit(i->operand2.get());
            break;
        }
        case Runq::NodeType::Compare: {
            auto i = static_cast<Runq::CompareNode*>(node);
            visit(i->operand1.get());
            visit(i->operand2.get());
            break;
        }
        default: break; // leaf nodes: IntLiteral, VarLoad, etc. — nothing to recurse into
    }
}

void Checker::check(Runq::Ast& ast) {
    if (!ast.root) { Log::error("no AST found", 0, 0, ""); return; } // todo: source file

    if (ast.root->type == Runq::NodeType::Root) {
        auto node = static_cast<Runq::RootNode*>(ast.root.get());

        for (const auto& statement : node->body) { // pass one
            if (statement->type == Runq::NodeType::Func) addFnEntry(static_cast<Runq::FuncNode*>(statement.get()));
            else if (statement->type == Runq::NodeType::ExternFunc) addExternFnEntry(static_cast<Runq::ExternFuncNode*>(statement.get()));
        }

        for (const auto& statement : node->body) { // pass one
            visit(statement.get());
        }
    }
}

