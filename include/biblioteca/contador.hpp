#pragma once

namespace biblioteca {
template <typename T>
class ContadorDeInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    ContadorDeInstancias() { ++vivos; ++criados; }
    ContadorDeInstancias(const ContadorDeInstancias&) { ++vivos; ++criados; }
    ~ContadorDeInstancias() { --vivos; }
};
}
