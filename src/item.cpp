#include "biblioteca/item.hpp"
#include <utility>

namespace biblioteca {
Item::Item(std::string titulo, std::string autor)
    : titulo_(std::move(titulo)), autor_(std::move(autor)) {}

std::string Item::resumo() const {
    return tipo() + ": " + titulo_ + " — " + autor_ + " — " + detalhes();
}

const std::string& Item::titulo() const { return titulo_; }
const std::string& Item::autor() const { return autor_; }
}
