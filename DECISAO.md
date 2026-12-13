# Decisões do projeto

## Unidade II

1. `Item` é abstrata porque um item genérico da coleção não tem um tipo nem detalhes próprios; cada publicação concreta precisa responder isso.
2. `Livro` e `Revista` são substituíveis por `Item`; `Livro` também cumpre o contrato `Descritivel`. `Acervo` deriva privadamente de `vector` porque é uma coleção de publicações, não uma sequência genérica que o chamador possa alterar livremente.
3. `Acervo` é dono de cada item por `unique_ptr`; ao terminar o escopo, o vetor destrói os objetos e os contadores voltam a zero.
4. `operator<<` é livre porque o operando à esquerda é `ostream`; `operator+=` é membro porque acrescenta um item ao acervo à esquerda.

Assistente usado: OpenAI Codex, para revisão de código