# 🍔 Estoque da Lanchonete

Trabalho de Algoritmos e Estruturas de Dados I — UFMA.

Programa em C para gerenciar o estoque de uma lanchonete pelo terminal. O projeto demonstra o uso de estruturas, ponteiros, listas encadeadas e alocação dinâmica de memória.

## Como o estoque funciona

Cada produto tem um código único, um nome, um preço unitário e uma quantidade em estoque. Cada nó da lista guarda um produto e um ponteiro para o próximo nó.

Ao cadastrar um produto, o programa aloca um novo nó com `malloc` e o insere no início da lista. Ao remover um produto, ajusta os ponteiros para retirar o nó da lista e libera sua memória com `free`. Se o produto removido for o primeiro, o próximo nó passa a ser o início da lista.

## Funcionalidades

| Opção | Ação |
| --- | --- |
| `1` | Listar os produtos com código, nome, preço e quantidade. |
| `2` | Vender por código, calcular o valor da venda e descontar as unidades do estoque. |
| `3` | Cadastrar um produto com código, nome, preço e quantidade inicial. |
| `4` | Editar o preço e a quantidade de um produto existente. |
| `5` | Remover um produto pelo código. |
| `6` | Mostrar o número de produtos cadastrados, o total de unidades e o valor total em estoque. |
| `0` | Encerrar o programa e liberar a memória da lista. |

O valor total em estoque é a soma de `preço unitário × quantidade` de cada produto. Com a lista vazia, os três totais da opção `6` são zero.

## Regras e limitações

- O cadastro exige código inteiro positivo e sem duplicatas, nome preenchido, preço maior que zero e quantidade inicial maior ou igual a zero.
- A venda exige uma quantidade inteira positiva e estoque suficiente.
- Nas entradas de preço, use ponto como separador decimal, por exemplo: `4.50`.
- Os dados ficam em memória durante a execução. As alterações feitas no menu são perdidas ao fechar o programa.

## Arquivos do projeto

| Arquivo | Responsabilidade |
| --- | --- |
| `Codigo em C.c` | Menu, leitura e validação das entradas e chamadas às funções do estoque. |
| `estoque.c` | Operações da lista e estatísticas do estoque. |
| `estoque.h` | Estruturas e declarações das funções do módulo de estoque. |

## Como compilar e executar no Windows

Com o GCC instalado, abra o PowerShell ou o Prompt de Comando na pasta do projeto. Compile os dois arquivos `.c` juntos:

```cmd
gcc -std=c11 -Wall -Wextra "Codigo em C.c" estoque.c -o lanchonete.exe
```

Depois execute:

```cmd
.\lanchonete.exe
```

## Integrantes

- Weslley Romeu Rego
- Camilla Victoria Ferreira Costa
- Francinalda de Araujo Maia