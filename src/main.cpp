#include "biblioteca/contrato.hpp"
#include <iostream>
#include <memory>

using namespace biblioteca;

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
        std::cout << "  dentro: livros vivos=" << Livro::vivos << " criados=" << Livro::criados
                  << "; revistas vivas=" << Revista::vivos << " criadas=" << Revista::criados << '\n';
    }
    std::cout << "  depois: livros vivos=" << Livro::vivos << "; revistas vivas=" << Revista::vivos << '\n';
    std::cout << "vivos=" << Livro::vivos + Revista::vivos << '\n';
}
