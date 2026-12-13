#include "biblioteca/terminal.hpp"
#include <string>

namespace biblioteca {
Terminal::Terminal(const Servico& servico) : servico_(servico) {}
std::string Terminal::texto() const {
    return "Publicações no acervo: " + std::to_string(servico_.acervo().size());
}
}
