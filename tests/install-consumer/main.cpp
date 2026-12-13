#include <tessera/current/core/lexer.hpp>

int main() {
    const tessera::common::Token token;
    return token.m_tokenKind == tessera::common::TokenKind::Invalid ? 0 : 1;
}
