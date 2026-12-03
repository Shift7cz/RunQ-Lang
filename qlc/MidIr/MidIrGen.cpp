#include "MidIrGen.hpp"
#include "../Checker/Logger.hpp"
#include "AslNode.hpp"

std::vector<std::unique_ptr<AslNode>> MidIrGen::flattenBody(std::vector<std::unique_ptr<AstNode>> body) {
    for (int i = 0; i = body.size(); i++) {
        switch (body[i]->type) {
            case AstNodeType::Return:
                break;
            case AstNodeType::If:
                break;
            case AstNodeType::While:
                break;
            case AstNodeType::VarDeclare:
                break;
            case AstNodeType::VarLoad:
                break;
            case AstNodeType::FuncLoad:
                break;
            case AstNodeType::VarMod:
                break;
            default:
                Log::error("Bad node type in flattenBody", 0, 0, "");
                return {};
            // rest of ast node types isnt required, it will be handled per case inside these
        }
    }
}

ExternFuncAslNode MidIrGen::flattenExternFn(ExternFuncAstNode * node) {
    auto efn = ExternFuncAslNode(ExternFunc);

    efn.identifier = asl.addEntry(node->identifier);

    for (int i = 0; i < node->args.size(); i++) { // handles arguments
        int id = asl.addEntry(node->args[i].identifier); // gets the arguments unique id and logs it
        efn.args.push_back({id, node->args[i].type}); // makes new argument inside the Asl node
    }

    efn.returnType = node->returnType;
    return efn;
}

FuncAslNode MidIrGen::flattenFn(FuncAstNode *node) {
    auto fn = FuncAslNode(Func);

    fn.identifier = asl.addEntry(node->identifier);

    for (int i = 0; i < node->args.size(); i++) { // handles arguments
        int id = asl.addEntry(node->args[i].identifier); // gets the arguments unique id and logs it
        fn.args.push_back({id, node->args[i].type}); // makes new argument inside the Asl node
    }



    fn.returnType = node->returnType;
    return fn;
}

void MidIrGen::flattenAst(Ast ast) {
    if (!ast.root) { Log::error("no AST found in MidIr", 0, 0, ""); return; }
    if (ast.root->type != AstNodeType::Root) { Log::error("Ast root isnt root in MidIr", 0, 0, ""); return; }

    auto node = static_cast<RootNode*>(ast.root.get());

    for (int i = 0; i < node->body.size(); i++) {
        switch (node->body[i]->type) {
            case AstNodeType::Func:
                asl.add(flattenFn(static_cast<FuncAstNode*>(node->body[i].get())));
                break;
            case AstNodeType::ExternFunc:
                asl.add(flattenExternFn(static_cast<ExternFuncAstNode*>(node->body[i].get())));
                break;
            // todo: structs, objects, enums, go here
            default:
                Log::error("Unknown root type in ast", 0, 0, ""); // todo: put error handling for this into parser
                return;
        }
    }
}
