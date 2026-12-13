#include "biblioteca/contrato.hpp"
#include "biblioteca/colecao.hpp"
#include "biblioteca/servico.hpp"
#include "biblioteca/terminal.hpp"
#include <iostream>
#include <memory>
#include <string>

using namespace biblioteca;
using ContadorLivro = ContadorDeInstancias<Livro>;
using ContadorRevista = ContadorDeInstancias<Revista>;

void mostrar_resultado(const Resultado& resultado) {
    if (const auto* texto = std::get_if<std::string>(&resultado)) std::cout << "  " << *texto << '\n';
    else std::cout << "  recusado: " << descrever(std::get<Motivo>(resultado)) << '\n';
}

int main() {
    std::cout << "=== 1. acervo polimorfico ===\n";
    {
        Acervo acervo;
        acervo += std::make_unique<Livro>("Dom Casmurro", "Machado de Assis", 1899);
        acervo += std::make_unique<Revista>("Ciência Hoje", "SBPC", 2025);
        acervo += std::make_unique<Livro>("O Alienista", "Machado de Assis", 1882);
        for (const auto& item : acervo) std::cout << "  " << *item << '\n';
        std::cout << "=== 2. operadores ===\n  itens no acervo: " << acervo.size() << '\n';
    }

    std::cout << "=== 3. contadores ===\n";
    {
        Livro livro("Quincas Borba", "Machado de Assis", 1891);
        Revista revista("Superinteressante", "Abril", 2026);
        std::cout << "  dentro: livros vivos=" << ContadorLivro::vivos
                  << " criados=" << ContadorLivro::criados
                  << "; revistas vivas=" << ContadorRevista::vivos
                  << " criadas=" << ContadorRevista::criados << '\n';
    }
    std::cout << "  depois: livros vivos=" << ContadorLivro::vivos
              << "; revistas vivas=" << ContadorRevista::vivos << '\n';

    std::cout << "=== 4. templates ===\n";
    Colecao<int> anos;
    Colecao<std::string> assuntos;
    anos += 1899;
    assuntos += "Literatura brasileira";
    std::cout << "  ano=" << anos.rotulo(anos.em(0))
              << "; assunto=" << assuntos.rotulo(assuntos.em(0)) << '\n';
    std::cout << "  contadores: livros=" << ContadorLivro::criados
              << "; revistas=" << ContadorRevista::criados << '\n';

    std::cout << "=== 5. erros ===\n";
    {
        Servico servico;
        mostrar_resultado(servico.cadastrar("Memórias Póstumas", "Machado de Assis", 1881));
        mostrar_resultado(servico.cadastrar("", "Machado de Assis", 1881));
        mostrar_resultado(servico.cadastrar("Livro", "", 1881));
        mostrar_resultado(servico.cadastrar("Livro", "Autor", 0));
        mostrar_resultado(servico.cadastrar("Memórias Póstumas", "Machado de Assis", 1881));
        if (const auto livro = servico.buscar("desconhecido")) std::cout << "  busca: " << *livro << '\n';
        else std::cout << "  busca ausente: nullopt\n";

        const auto resposta = interpretar_livro("", "Autor", 1881);
        std::cout << "  variant: " << descrever(std::get<Motivo>(resposta)) << "; exigir: ";
        try {
            exigir_livro("", "Autor", 1881);
        } catch (const DadoInvalido& erro) {
            std::cout << erro.what() << " [" << erro.campo() << "]\n";
        }

        Livro livro("Livro emprestado", "Autor", 2020);
        livro.emprestar();
        try {
            servico.exigir_disponivel(livro);
        } catch (const LivroIndisponivel& erro) {
            std::cout << "  empréstimo: " << erro.what() << " [" << erro.codigo() << "]\n";
        }
        Terminal terminal(servico);
        std::cout << "  " << terminal.texto() << '\n';
    }

    std::cout << "vivos=" << ContadorLivro::vivos + ContadorRevista::vivos << '\n';
}
