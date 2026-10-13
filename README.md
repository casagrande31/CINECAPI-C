# Relatório – 1º Estudo Dirigido: Estruturas de Dados 2026/1

**Disciplina:** Estruturas de Dados | **Professor**: Luiz Baroni  
**Curso:** Analise e Desenvolvimento de Sistemas – Universidade Tuiuti do Paraná  
**Alunos:** Arthur Ganzert | Vitor Casagrande

---

## 1. Descrição do Sistema

O sistema desenvolvido, chamado CineCapi, simula a venda de ingressos de um cinema. A ideia é usar uma fila circular para gerenciar os clientes esperando para comprar, e pilhas para armazenar os ingressos disponíveis de cada filme. Tudo implementado em C com vetores estáticos, sem alocação dinâmica.

---

## 2. Estruturas de Dados

### 2.1 Ingresso e Cliente

O `struct Ingresso` guarda as informações de um ingresso: nome do filme, número da sala, horário e preço. O `struct Cliente` guarda nome e idade do cliente, além de um campo `ing` do tipo `Ingresso` que só é preenchido no momento da compra.

### 2.2 Pilha

Implementada com vetor estático de `Ingresso` e um índice `topo`. As operações `push` e `pop` funcionam em O(1). Existe também uma função de busca que percorre a pilha sem remover nada, usada para localizar ingressos por filme.

Criamos uma pilha por filme — no total, três.

### 2.3 Fila Circular

Implementada com vetor estático de `Cliente` e três variáveis de controle: `ini`, `fim` e `tam`. O comportamento circular é feito com o operador módulo (`% MAX_FILA`), o que evita o problema clássico das filas lineares em vetor, onde o início fica avançando e as posições anteriores ficam inutilizadas.

Temos a `fila_compra`, que é a fila principal de clientes aguardando atendimento, e uma fila por sala (`sala[0..2]`) para onde os clientes vão depois de comprar o ingresso.

---

## 3. Funcionamento

O menu tem cinco opções além de sair:

- **Opção 1** – preenche tudo automaticamente: 10 ingressos em cada pilha e 10 clientes na fila de compra.
- **Opção 2** – vende um ingresso: retira o primeiro cliente da fila, desempilha um ingresso do filme escolhido, associa os dois e enfileira o cliente na fila da sala correspondente.
- **Opção 3** – repete o processo da opção 2 até esvaziar a fila de clientes ou acabar os ingressos do filme escolhido.
- **Opção 4** – busca: cliente pelo nome na fila de compra, ou ingresso pelo filme na pilha.
- **Opção 5** – imprime qualquer estrutura individualmente, ou todas de uma vez.

---

## 4. Decisões de Implementação

A fila circular foi escolhida justamente para aproveitar bem o vetor — em vez de desperdiçar posições conforme o `ini` avança, o módulo faz ela "dar a volta" no array. Para a pilha, o vetor com `topo` é a solução mais simples e resolve bem o comportamento LIFO necessário para o estoque de ingressos.

Os dados da opção automática estão hardcoded mesmo, porque facilita a demonstração sem precisar ficar digitando tudo na mão.

---

## 5. Compilação

```bash
gcc -Wall -o cinecapi cinecapi.c
./cinecapi
```

No Windows com MinGW:
```bash
gcc -Wall -o cinecapi.exe cinecapi.c
cinecapi.exe
```

Sem dependências externas, só `stdio.h`, `stdlib.h` e `string.h`.

---

## 6. Divisão de Tarefas

| Membro | Responsabilidades |
|--------|------------------|
| Arthur Ganzert | Desenvolvimento conjunto de todas as etapas: structs, pilha, fila circular, menu e relatório |
| Vitor Casagrande | Desenvolvimento conjunto de todas as etapas: structs, pilha, fila circular, menu e relatório |

---

*Entrega: 22/04/2026 – via Teams da disciplina*
