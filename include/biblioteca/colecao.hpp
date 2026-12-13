#pragma once
#include "biblioteca/item.hpp"
#include <algorithm>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace biblioteca {
template <typename T>
class Colecao : private std::vector<T> {
    static_assert(std::is_move_constructible_v<T>, "O item precisa poder ser movido para dentro da coleção.");
    static_assert(!std::is_pointer_v<T>, "Use valores ou ponteiros inteligentes, não ponteiros crus.");
    using Vetor = std::vector<T>;

public:
    using Vetor::size;
    using Vetor::begin;
    using Vetor::end;

    Colecao& operator+=(T item) {
        this->push_back(std::move(item));
        return *this;
    }
    const T& em(std::size_t indice) const { return Vetor::at(indice); }
    bool contem(const T& item) const { return std::find(begin(), end(), item) != end(); }
    std::string rotulo(const T& item) const {
        if constexpr (std::is_same_v<T, std::string>) return item;
        else return std::to_string(item);
    }
};

using Acervo = Colecao<std::unique_ptr<Item>>;
}
