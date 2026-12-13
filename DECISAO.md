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
