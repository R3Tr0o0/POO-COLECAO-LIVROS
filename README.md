# Coleção de livros — v2.0

O projeto organiza livros e revistas por título, autor e dados de publicação. O acervo é dono dos itens e permite consultar os objetos pela classe base, sem precisar perguntar qual tipo concreto está armazenado.

Na v2.0, `Colecao<T>` reaproveita a mesma ideia para guardar anos e assuntos. O serviço valida cadastros e mostra três formas de tratar falhas: `optional`, `variant` e exceções.

## Compilar e executar

```sh
make verifica
make roda
```

## Classes principais

| Tipo | Papel | Herança |
|---|---|---|
| `Item` | base abstrata | base polimórfica |
| `Descritivel` | contrato puro para livros | interface sem dados |
| `Livro` | livro concreto | `Item`, `Descritivel` e contador CRTP |
| `Revista` | revista concreta | `Item` e contador CRTP |
| `Acervo` | coleção que guarda publicações | especialização de `Colecao<unique_ptr<Item>>`, com vetor privado |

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
=== 4. templates ===
  ano=1899; assunto=Literatura brasileira
  contadores: livros=3; revistas=2
=== 5. erros ===
  Memórias Póstumas — Machado de Assis (1881)
  recusado: título vazio
  recusado: autor vazio
  recusado: ano inválido
  recusado: livro já cadastrado
  busca ausente: nullopt
  variant: título vazio; exigir: título vazio [dados do livro]
  empréstimo: livro já emprestado [1]
vivos=0
```
