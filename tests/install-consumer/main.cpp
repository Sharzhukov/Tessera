#include <tessera/current/core/lexer.hpp>

int main() {
    const auto token = tessera::common::AtomDataType::e_unknown;
    return token == tessera::common::AtomDataType::e_unknown ? 0 : 1;
}
