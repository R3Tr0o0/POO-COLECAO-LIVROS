#pragma once
#include <stdexcept>
#include <string>
#include <string_view>

namespace biblioteca {
class ErroBiblioteca : public std::runtime_error {
public:
    explicit ErroBiblioteca(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

class DadoInvalido : public ErroBiblioteca {
public:
    DadoInvalido(const std::string& mensagem, std::string_view campo)
        : ErroBiblioteca(mensagem), campo_(campo) {}
    std::string_view campo() const { return campo_; }
private:
    std::string_view campo_;
};

class LivroIndisponivel : public ErroBiblioteca {
public:
    LivroIndisponivel(const std::string& mensagem, int codigo)
        : ErroBiblioteca(mensagem), codigo_(codigo) {}
    int codigo() const { return codigo_; }
private:
    int codigo_;
};
}
