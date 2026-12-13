#include "biblioteca/servico.hpp"

namespace biblioteca {
std::string_view descrever(Motivo motivo) {
    switch (motivo) {
    case Motivo::titulo_vazio: return "título vazio";
    case Motivo::autor_vazio: return "autor vazio";
    case Motivo::ano_invalido: return "ano inválido";
    case Motivo::livro_duplicado: return "livro já cadastrado";
    }
    return "motivo desconhecido";
}

Resultado interpretar_livro(const std::string& titulo, const std::string& autor, int ano) {
    if (titulo.empty()) return Motivo::titulo_vazio;
    if (autor.empty()) return Motivo::autor_vazio;
    if (ano <= 0) return Motivo::ano_invalido;
    return titulo + " — " + autor + " (" + std::to_string(ano) + ")";
}

std::string exigir_livro(const std::string& titulo, const std::string& autor, int ano) {
    const auto resultado = interpretar_livro(titulo, autor, ano);
    if (const auto* texto = std::get_if<std::string>(&resultado)) return *texto;
    const auto motivo = std::get<Motivo>(resultado);
    throw DadoInvalido(std::string(descrever(motivo)), "dados do livro");
}

Resultado Servico::cadastrar(const std::string& titulo, const std::string& autor, int ano) {
    auto resultado = interpretar_livro(titulo, autor, ano);
    if (const auto* motivo = std::get_if<Motivo>(&resultado)) return *motivo;
    if (buscar(titulo)) return Motivo::livro_duplicado;
    acervo_ += std::make_unique<Livro>(titulo, autor, ano);
    return resultado;
}

std::optional<std::string> Servico::buscar(const std::string& titulo) const {
    for (const auto& item : acervo_) {
        if (item->titulo() == titulo) return item->resumo();
    }
    return std::nullopt;
}

const Acervo& Servico::acervo() const { return acervo_; }

void Servico::exigir_disponivel(const Livro& livro) const {
    if (livro.emprestado()) throw LivroIndisponivel("livro já emprestado", 1);
}
}
