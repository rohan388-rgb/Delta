#pragma once

#include <string>
#include<vector>
using namespace std;


enum class TokenType {
    exit,
    int_lit,
    semi
};


struct Token {
    TokenType type;
    optional<string> value {};
};

class Tokenizer {
public:
    inline explicit Tokenizer(const string& src)
        : m_src(move(src))
    {
    }

    inline vector<Token> tokenize() {
        vector<Token>tokens;
        string buf{};

        while (peek().has_value()) {
            if (isalpha(peek().value())){
                buf.push_back(consume());
                while (peek().has_value() && isalnum(peek().value())) {
                    buf.push_back(consume());
                }
                if (buf == "exit") {
                    tokens.push_back({.type = TokenType::exit});
                    buf.clear();
                    continue;
                }
                else {
                    cerr<<"you messed up"<<endl;
                    exit(EXIT_FAILURE);
                }
            }
            else if (isdigit(peek().value())) {
                buf.push_back(consume());
                while (peek().has_value() && isdigit(peek().value())) {
                    buf.push_back(consume());
                }
                tokens.push_back({.type = TokenType::int_lit, .value=buf});
                buf.clear();
                continue;
            }
            else if (peek().value() == ';') {
                consume();
                tokens.push_back({.type = TokenType::semi});
                continue;
            }
            else if (isspace(peek().value())) {
                consume();
                continue;
            }else {
                cerr<<"you messed up"<<endl;
                exit(EXIT_FAILURE);
            }
        }
        m_index=0;
        return tokens;

    }

private:
    [[nodiscard]] optional<char> peek(int ahead=0) const {
        if (m_index + ahead >= m_src.length()) {
            return{};
        }else {
            return m_src[m_index+ahead];
        }
    }

    char consume() {
        return m_src.at(m_index++);
    }

    const string m_src;
    int m_index=0;
};