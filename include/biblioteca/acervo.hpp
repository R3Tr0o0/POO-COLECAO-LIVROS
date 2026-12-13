#pragma once
#include "biblioteca/item.hpp"
#include <memory>
#include <ostream>
#include <vector>

namespace biblioteca {
class Acervo final : private std::vector<std::unique_ptr<Item>> {
    using Vetor = std::vector<std::unique_ptr<Item>>;
public:
    using Vetor::size;
    using Vetor::begin;
    using Vetor::end;

    Acervo& operator+=(std::unique_ptr<Item> item) {
        push_back(std::move(item));
        return *this;
    }
};

inline std::ostream& operator<<(std::ostream& saida, const Item& item) {
    return saida << item.resumo();
}
}
