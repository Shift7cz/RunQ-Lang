#pragma once
#include <string_view>
#include <iomanip>
namespace Microq {
    enum TokenType {
        Identifier, // eg "main" or "myVariable"

        // keyword
        Return,
        Fn,
        Entry,
        Let,
        If,
        Else,
        While,
        Extern,

        // literal (raw data)
        IntLiteral,
        FloatLiteral,
        BoolLiteral,
        CharLiteral,

        // Types
        SignedInt, // i<n>
        UnsignedInt, // u<n>
        F64,
        F32,
        Bool,
        Char,
        Void,

        // math operators
        Plus, // '+'
        Dash, // '-'
        Star, // '*'
        Slash, // '/'

        // symbols
        OpenParen, // '('
        ClosedParen, // ')'
        OpenBrace, // '{'
        ClosedBrace, // '}'
        Semicolon, // ';'
        Colon, // ':'
        Tilde, // '~'
        Equals, // '='
        Comma, // ','

        // compressions
        IsEqualTo, // ==
        NotEqualTo, // !=
        LessThan, // <
        GreaterThan, // >
        LessOrEqual, // <=
        GreaterOrEqual, // >=

        // Special
        EndOfFile,
        Comment,
        Unknown // for unknown
    };

    struct Token {
        TokenType type;
        std::string data;
        size_t line;
        size_t column;
        std::string source;
    };

    inline std::string_view tokenTypeToString(TokenType type) { // helper, {ai/2}
        switch (type) {
            case TokenType::Identifier:  return "Identifier";
            case TokenType::Return:      return "Return";
            case TokenType::Fn:          return "Fn";
            case TokenType::Let:         return "Let";
            case TokenType::If:          return "If";
            case TokenType::Entry:       return "Entry";
            case TokenType::Else:        return "Else";
            case TokenType::While:       return "While";
            case TokenType::Extern:      return "Extern";
            case TokenType::IntLiteral:  return "IntLiteral";
            case TokenType::FloatLiteral: return "FloatLiteral";
            case TokenType::BoolLiteral: return "BoolLiteral";
            case TokenType::CharLiteral: return "CharLiteral";
            case TokenType::SignedInt:   return "Int";
            case TokenType::UnsignedInt: return "UInt";
            case TokenType::F64:         return "F64";
            case TokenType::Bool:        return "Bool";
            case TokenType::Char:        return "Char";
            case TokenType::Plus:        return "Plus";
            case TokenType::Dash:        return "Dash";
            case TokenType::Star:        return "Star";
            case TokenType::Slash:       return "Slash";
            case TokenType::OpenParen:   return "OpenParen";
            case TokenType::ClosedParen: return "ClosedParen";
            case TokenType::OpenBrace:   return "OpenBrace";
            case TokenType::ClosedBrace: return "ClosedBrace";
            case TokenType::Semicolon:   return "Semicolon";
            case TokenType::Colon:       return "Colon";
            case TokenType::Tilde:       return "Tilde";
            case TokenType::Equals:      return "Equals";
            case TokenType::Comma:       return "Comma";
            case TokenType::IsEqualTo:   return "IsEqualTo";
            case TokenType::NotEqualTo:  return "NotEqualTo";
            case TokenType::LessThan:    return "LessThan";
            case TokenType::GreaterThan: return "GreaterThan";
            case TokenType::LessOrEqual: return "LessOrEqual";
            case TokenType::GreaterOrEqual: return "GreaterOrEqual";
            case TokenType::EndOfFile:   return "EndOfFile";
            case TokenType::Comment:     return "Comment";
            case TokenType::Unknown:     return "Unknown";
        }
        return "InvalidType"; // Fallback safety
    }

    // Format the token output
    inline std::ostream& operator<<(std::ostream& os, const Token& token) { // helper for debuting
        os << "[" << token.line << ":" << token.column << "] "
           << std::left << std::setw(15) << tokenTypeToString(token.type)
           << " -> '" << token.data << "'";
        return os;
    }
}