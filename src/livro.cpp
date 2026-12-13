#include "biblioteca/livro.hpp"
#include <string>
#include <utility>

namespace biblioteca {
Livro::Livro(std::string titulo, std::string autor, int ano)
    : Item(std::move(titulo), std::move(autor)), ano_(ano) {}
Livro::~Livro() = default;
std::string Livro::tipo() const { return "Livro"; }
std::string Livro::detalhes() const { return "publicado em " + std::to_string(ano_); }
std::string Livro::texto_curto() const { return "Livro: " + titulo(); }
bool Livro::emprestar() {
    if (emprestado_) return false;
    emprestado_ = true;
    return true;
}
bool Livro::emprestado() const { return emprestado_; }
}
