#pragma once
#include "biblioteca/colecao.hpp"
#include <ostream>

namespace biblioteca {
inline std::ostream& operator<<(std::ostream& saida, const Item& item) {
    return saida << item.resumo();
}
}
