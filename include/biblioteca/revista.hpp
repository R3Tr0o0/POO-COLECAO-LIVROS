#pragma once
#include "biblioteca/item.hpp"
#include "biblioteca/contador.hpp"

namespace biblioteca {
class Revista final : public Item, public ContadorDeInstancias<Revista> {
public:
    Revista(std::string titulo, std::string autor, int edicao);
    ~Revista() override;
    std::string tipo() const override;
    std::string detalhes() const override;

private:
    int edicao_;
};
}
