# Coleção de livros — v1.0

Este projeto organiza uma coleção pessoal de livros e revistas. Cada item guarda título e autor, e as classes concretas acrescentam o dado que importa para cada publicação: ano do livro ou número da edição da revista.

O acervo é dono dos itens e pode percorrê-los pela classe base. O terminal mostra os resumos, demonstra os operadores e confere os contadores de vida dos objetos.

## Compilar e executar

```sh
make verifica
make roda
```

## Classes

| Classe | Papel | Herança |
|---|---|---|
| `Item` | base abstrata de publicação | base polimórfica |
| `Descritivel` | contrato de texto curto | interface pura |
| `Livro` | livro da coleção | `Item` e `Descritivel`, publicamente |
| `Revista` | revista da coleção | `Item`, publicamente |
| `Acervo` | dono da coleção | herança privada de `std::vector` |

## Saída de `make roda`

```text
=== 1. acervo polimorfico ===
  Livro: Dom Casmurro — Machado de Assis — publicado em 1899
  Revista: Ciência Hoje — SBPC — edição 2025
  Livro: O Alienista — Machado de Assis — publicado em 1882
=== 2. operadores ===
  itens no acervo: 3
=== 3. contadores ===
  dentro: livros vivos=1 criados=3; revistas vivas=1 criadas=2
  depois: livros vivos=0; revistas vivas=0
vivos=0
```
