#pragma once
#include "biblioteca/item.hpp"
#include "biblioteca/contador.hpp"
#include <string>

namespace biblioteca {
class Livro final : public Item, public Descritivel, public ContadorDeInstancias<Livro> {
public:
    Livro(std::string titulo, std::string autor, int ano);
    ~Livro() override;
    std::string tipo() const override;
    std::string detalhes() const override;
    std::string texto_curto() const override;
    bool emprestar() override;
    bool emprestado() const;

private:
    int ano_;
    bool emprestado_ = false;
};
}
