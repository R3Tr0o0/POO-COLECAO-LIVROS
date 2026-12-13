#pragma once
#include <string>

namespace biblioteca {
class Item {
public:
    Item(std::string titulo, std::string autor);
    Item(const Item&) = delete;
    Item& operator=(const Item&) = delete;
    virtual ~Item() = default;

    virtual std::string tipo() const = 0;
    virtual std::string detalhes() const = 0;
    std::string resumo() const;
    const std::string& titulo() const;

private:
    std::string titulo_;
    std::string autor_;
protected:
    const std::string& autor() const;
};

class Descritivel {
public:
    virtual ~Descritivel() = default;
    virtual std::string texto_curto() const = 0;
    virtual bool emprestar() = 0;
};
}
