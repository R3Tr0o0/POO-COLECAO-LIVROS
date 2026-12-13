#pragma once
#include <string>

namespace biblioteca {
class Apresentavel {
public:
    virtual ~Apresentavel() = default;
    virtual std::string texto() const = 0;
};
}
