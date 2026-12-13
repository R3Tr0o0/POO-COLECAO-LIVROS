#pragma once
#include "biblioteca/item.hpp"

namespace biblioteca {
class Revista final : public Item {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    Revista(std::string titulo, std::string autor, int edicao);
    ~Revista() override;
    std::string tipo() const override;
    std::string detalhes() const override;

private:
    int edicao_;
};
}
