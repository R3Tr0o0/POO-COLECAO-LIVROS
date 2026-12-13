#pragma once
#include "biblioteca/apresentavel.hpp"
#include "biblioteca/servico.hpp"

namespace biblioteca {
class Terminal final : public Apresentavel {
public:
    explicit Terminal(const Servico& servico);
    std::string texto() const override;
private:
    const Servico& servico_;
};
}
