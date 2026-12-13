# Coleção de livros — v3.0

O projeto cataloga livros e revistas. O núcleo mantém os dados, valida cadastros e responde buscas; ele não depende do terminal nem do Qt. O acervo usa `unique_ptr` para ser dono dos itens e a coleção Qt mostra um resumo dos mesmos objetos.

A v3.0 mantém o programa de terminal e acrescenta uma janela Qt Widgets. Os dois executáveis usam a mesma biblioteca. A janela cadastra e busca livros, mostra recusas no status e abre um diálogo quando uma exceção é lançada.

## Compilar no Windows com MSYS2

Abra o terminal **MSYS2 UCRT64**, instale os pacotes necessários e compile:

```sh
pacman -S --needed make mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base
make limpa
make
```

O comando `make` cria `build/biblioteca_terminal.exe` e `build/biblioteca_gui.exe`. Para abrir a janela:

```sh
./build/biblioteca_gui.exe
```

Para rodar o terminal, use `./build/biblioteca_terminal.exe`. Para compilar só o núcleo e o terminal, sem procurar Qt:

```sh
cmake -S . -B build-sem-qt -DBIBLIOTECA_BUILD_GUI=OFF
cmake --build build-sem-qt
```

## Classes principais

| Tipo | Papel | Herança |
|---|---|---|
| `Item` | base abstrata das publicações | base polimórfica |
| `Descritivel` | contrato cumprido pelo livro | interface pura |
| `Livro` | livro concreto | `Item`, `Descritivel` e contador CRTP |
| `Revista` | revista concreta | `Item` e contador CRTP |
| `Acervo` | coleção polimórfica | especialização com vetor privado |
| `Janela` | interface Qt | `QWidget` primeiro, depois `Apresentavel` |
| `Terminal` | interface de texto | `Apresentavel` |

## Saída do terminal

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
  Publicações no acervo: 1
vivos=0
```
