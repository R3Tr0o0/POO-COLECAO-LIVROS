#include "biblioteca/revista.hpp"
#include <string>
#include <utility>

namespace biblioteca {
Revista::Revista(std::string titulo, std::string autor, int edicao)
    : Item(std::move(titulo), std::move(autor)), edicao_(edicao) {
    ++vivos;
    ++criados;
}
Revista::~Revista() { --vivos; }
std::string Revista::tipo() const { return "Revista"; }
std::string Revista::detalhes() const { return "edição " + std::to_string(edicao_); }
}
