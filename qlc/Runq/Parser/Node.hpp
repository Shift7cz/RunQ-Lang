#pragma once

#include <vector>
#include <memory>
#include "../Lexer/Token.hpp"
#include "../../Type/Type.hpp"

namespace Runq {
    enum class NodeType {
        Unassigned,

        Root, // the main node under which the AST lives

        Func,
        ExternFunc,
        Return,
        If, // contains else as optional data
        While,
        VarDeclare,
        VarLoad,
        FuncLoad,
        VarMod,
        IntLiteral,
        FloatLiteral,
        BoolLiteral,
        CharLiteral,
        MathOperator,
        Compare,
    };

    class Node {
    public:
        NodeType type;

        Node(NodeType t) : type(t) {}

        virtual ~Node() = default;
    };

    class RootNode : public Node {
    public:
        std::vector<std::unique_ptr<Node>> body;

        RootNode() : Node(NodeType::Root) {}
    };

    class UnassignedNode : public Node { // used for declaring before assignment.
    public:
        UnassignedNode() : Node(NodeType::Unassigned) {}
    };

    struct Argument {
        std::string identifier;
        Type type;
    };

    class FuncNode : public Node {
    public:
        std::string identifier;
        std::vector<Argument> args;
        Type returnType;
        std::vector<std::unique_ptr<Node>> body;

        FuncNode() : Node(NodeType::Func) {}
    };

    class ExternFuncNode : public Node {
    public:
        std::string identifier;
        std::vector<Argument> args;
        Type returnType; // only section types allowed

        ExternFuncNode() : Node(NodeType::ExternFunc) {}
    };

    class ReturnNode : public Node {
    public:
        std::unique_ptr<Node> body;
        ReturnNode() : Node(NodeType::Return) {}
    };

    class IfNode : public Node {
    public:
        std::unique_ptr<Node> condition;

        std::vector<std::unique_ptr<Node>> ifBody;
        std::vector<std::unique_ptr<Node>> elseBody;

        IfNode() : Node(NodeType::If) {}
    };

    class WhileNode : public Node {
    public:
        std::unique_ptr<Node> condition;

        std::vector<std::unique_ptr<Node>> body;

        WhileNode() : Node(NodeType::While) {}
    };

    class VarDeclareNode : public Node {
    public:
        std::unique_ptr<Node> body;
        std::string identifier;
        bool isMutable;
        Type valueType; // the type of the variable, only types allowed

        VarDeclareNode() : Node(NodeType::VarDeclare) {}
    };

    class VarLoadNode : public Node {
    public:
        std::string identifier;

        VarLoadNode() : Node(NodeType::VarLoad) {}
    };

    class FuncLoadNode : public Node {
    public:
        std::string identifier;
        std::vector<std::unique_ptr<Node>> args;

        FuncLoadNode() : Node(NodeType::FuncLoad) {}
    };

    class VarModNode : public Node {
    public:
        std::string identifier;
        std::unique_ptr<Node> body;

        VarModNode() : Node(NodeType::VarMod) {}
    };

    class IntLiteralNode : public Node {
    public:
        int value;
        Type type;
        IntLiteralNode() : Node(NodeType::IntLiteral) {}
    };

    class FloatLiteralNode : public Node { // todo: add typing when f32 is a thing as in int
    public:
        double value;
        FloatLiteralNode() : Node(NodeType::FloatLiteral) {}
    };

    class BoolLiteralNode : public Node {
    public:
        bool value;
        BoolLiteralNode() : Node(NodeType::BoolLiteral) {}
    };

    class CharLiteralNode : public Node {
    public:
        char value;
        CharLiteralNode() : Node(NodeType::CharLiteral) {}
    };

    class MathOperatorNode : public Node {
    public:
        TokenType operatorType; // only section math operators are allowed!
        std::unique_ptr<Node> operand1;
        std::unique_ptr<Node> operand2;

        MathOperatorNode() : Node(NodeType::MathOperator) {}
    };

    class CompareNode : public Node {
    public:
        TokenType compareType; // only section compressions allowed
        std::unique_ptr<Node> operand1;
        std::unique_ptr<Node> operand2;

        CompareNode() : Node(NodeType::Compare) {}
    };
}