#pragma once
#include "biblioteca/item.hpp"
#include <string>

namespace biblioteca {
class Livro final : public Item, public Descritivel {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    Livro(std::string titulo, std::string autor, int ano);
    ~Livro() override;
    std::string tipo() const override;
    std::string detalhes() const override;
    std::string texto_curto() const override;

private:
    int ano_;
};
}
