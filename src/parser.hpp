#pragma once
#include "tokenization.hpp"
using namespace std;

struct NodeExpr {
    Token int_lit;
};

struct NodeExit {
    NodeExpr expr;
};

class Parser {
public:
    inline explicit Parser(vector<Token> tokens)
        : m_tokens(move(tokens))
    {

    }

    optional<NodeExpr> parse_expr() {
        if (peek().has_value() && peek().value().type == TokenType::int_lit) {
            return NodeExpr{
                .int_lit = consume()
            };
        }
        else {
            return{};
        }
    }

    optional<NodeExit> parse() {
        optional<NodeExit> exit_node;
        while (peek().has_value()) {
            if (peek().value().type == TokenType::exit) {
                consume();
                if (auto node_expr = parse_expr()) {
                    exit_node = NodeExit{.expr = node_expr.value()};
                }else {
                    cerr<<"Invalid expression"<<endl;
                    exit(EXIT_FAILURE);
                }
                if (peek().has_value() && peek().value().type == TokenType::semi) {
                    consume();
                }else {
                    cerr<<"Invalid expression"<<endl;
                    exit(EXIT_FAILURE);
                }
            }
        }
        m_index=0;
        return exit_node;
    }

private:
    [[nodiscard]] optional<Token> peek(int ahead=0) const {
        if (m_index + ahead >= m_tokens.size()) {
            return{};
        }else {
            return m_tokens[m_index+ahead];
        }
    }

    inline Token consume() {
        return m_tokens.at(m_index++);
    }
    const vector<Token> m_tokens;
    int m_index=0;
};
