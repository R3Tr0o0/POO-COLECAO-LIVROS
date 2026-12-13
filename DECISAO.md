# Decisões do projeto

## Unidade II

1. `Item` é abstrata porque uma publicação genérica não tem tipo nem detalhes próprios; `Livro` e `Revista` fornecem essas respostas.
2. `Livro` e `Revista` substituem `Item`; `Livro` também cumpre `Descritivel`. `Acervo` mantém o vetor privado porque o chamador deve manipular publicações, não uma sequência genérica.
3. O acervo é dono dos itens por `unique_ptr`; o contêiner destrói cada item ao sair de escopo.
4. `operator<<` é livre porque o operando esquerdo é `ostream`; `operator+=` é membro porque altera o acervo à esquerda.

Assistente: OpenAI Codex, para revisão de código.

## Unidade III — templates e erros

5. `Colecao<T>` elimina versões separadas de listas de anos e assuntos; o mesmo tipo também guarda os ponteiros inteligentes do acervo.
6. O primeiro `static_assert` exige itens movíveis para transferi-los à coleção; o segundo proíbe ponteiros crus, que não declaram posse.
7. `optional` responde que uma busca não encontrou livro; `variant` devolve o livro ou o motivo da recusa; `exigir_livro` lança exceção quando não pode cumprir a promessa de devolver um texto válido.
8. O contador CRTP só registra vidas por tipo e não é usado por ponteiro de base; por isso não precisa de destrutor virtual. O construtor protegido impede criar um contador sem o tipo concreto.

## O que o compilador disse

Capturas feitas com GNU C++ 16.2.0 usando o portão de avisos do projeto.

1. Instanciando `Colecao<int*>`: `error: static assertion failed: Use valores ou ponteiros inteligentes, não ponteiros crus.`
2. Trocando `if constexpr` por `if`, `rotulo<int>` falha ao converter `int` para `std::string`, e `rotulo<std::string>` falha com `no matching function for call to 'to_string(const std::__cxx11::basic_string<char>&)'`.
3. Acrescentando `nova_causa` ao enum sem atualizar o switch: `error: enumeration value 'nova_causa' not handled in switch [-Werror=switch]`.

`make limpa` seguido de `make verifica` passou; a saída terminou em `vivos=0`.

## Unidade III — o segundo front-end

9. A validação e a busca saíram de `main` e foram para `Servico`; agora terminal e janela chamam o mesmo núcleo.
10. `BIBLIOTECA_BUILD_GUI` liga a GUI. `cmake -S . -B build -DBIBLIOTECA_BUILD_GUI=OFF` constrói sem executar `find_package(Qt6)`; com `ON`, o CMake procura Qt e constrói `biblioteca_gui`.
11. A janela é dona dos widgets pela árvore do Qt; o acervo do núcleo continua dono de cada publicação via `unique_ptr`. A conversão de `std::string` para `QString` só aparece em `janela.cpp`.
12. `QObject` tem identidade, pai, filhos e conexões. Duas bases QObject criariam duas identidades para a mesma janela; por isso `QWidget` é a primeira base e `Apresentavel`, sem estado, vem depois.

## O que o Qt disse

As quebras foram feitas em cópias temporárias e desfeitas antes do build final.

1. Com AUTOMOC desligado, a ligação falhou: `undefined reference to 'vtable for biblioteca::Janela'`.
2. Pondo `Apresentavel` antes de `QWidget`, o moc/compilador apontou: `error: 'staticMetaObject' is not a member of 'biblioteca::Apresentavel'`.
3. Fazendo `JanelaDupla` herdar de `QWidget` e `QLabel`, o moc avisou `Class JanelaDupla inherits from two QObject subclasses QWidget and QLabel. This is not supported!`; depois o compilador acusou `error: 'QObject' is an ambiguous base of 'JanelaDupla'`.

Com o código restaurado, `make limpa` e `make verifica` passaram em MSYS2 UCRT64 com Qt 6. A biblioteca, o terminal e a GUI foram compilados com o portão de avisos.
