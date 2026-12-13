#pragma once
#include "biblioteca/colecao.hpp"
#include "biblioteca/erros.hpp"
#include "biblioteca/livro.hpp"
#include <optional>
#include <string>
#include <string_view>
#include <variant>

namespace biblioteca {
enum class Motivo { titulo_vazio, autor_vazio, ano_invalido, livro_duplicado };
using Resultado = std::variant<std::string, Motivo>;

std::string_view descrever(Motivo motivo);
Resultado interpretar_livro(const std::string& titulo, const std::string& autor, int ano);
std::string exigir_livro(const std::string& titulo, const std::string& autor, int ano);

class Servico {
public:
    Resultado cadastrar(const std::string& titulo, const std::string& autor, int ano);
    std::optional<std::string> buscar(const std::string& titulo) const;
    const Acervo& acervo() const;
    void exigir_disponivel(const Livro& livro) const;

private:
    Acervo acervo_;
};
}
