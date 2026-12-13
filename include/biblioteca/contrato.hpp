#pragma once
#include "biblioteca/acervo.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"
#include <memory>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<biblioteca::Item>, "Item deve ser abstrato.");
static_assert(std::has_virtual_destructor_v<biblioteca::Item>, "Item precisa de destrutor virtual.");
static_assert(!std::is_copy_constructible_v<biblioteca::Item>, "Item não pode ser copiado.");
static_assert(sizeof(biblioteca::Descritivel) == sizeof(void*), "A interface não deve guardar dados.");
static_assert(!std::is_abstract_v<biblioteca::Livro>, "Livro deve ser concreto.");
static_assert(std::is_final_v<biblioteca::Livro>, "Livro deve ser final.");
static_assert(std::is_convertible_v<biblioteca::Livro*, biblioteca::Item*>, "Livro herda publicamente de Item.");
static_assert(std::is_base_of_v<biblioteca::Item, biblioteca::Livro>, "Livro deriva de Item.");
static_assert(std::is_base_of_v<biblioteca::Descritivel, biblioteca::Livro>, "Livro deriva de Descritivel.");
static_assert(std::is_convertible_v<biblioteca::Livro*, biblioteca::Descritivel*>, "Livro converte publicamente para Descritivel.");
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<biblioteca::Item>>, biblioteca::Acervo>, "Acervo deriva do vetor de itens.");
static_assert(!std::is_convertible_v<biblioteca::Acervo*, std::vector<std::unique_ptr<biblioteca::Item>>*>, "Acervo não expõe o vetor como base pública.");
