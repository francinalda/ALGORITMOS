#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include "estoque.h"

void venderProduto(struct Produto *produto, int quantidadePedida)
{
    if (quantidadePedida <= 0)
    {
        printf("tem que ter pelo menos uma unidade.\n");
    }
    else if (quantidadePedida > produto->quantidade)
    {
        printf("estoque insuficiente\n");
    }
    else
    {
        produto->quantidade = produto->quantidade - quantidadePedida;
        double totalVenda = produto->preco * quantidadePedida;
        printf("Pedido recebido.\n");
        printf("total da venda: R$ %.2f\n", totalVenda);
    }
}

int lerInteiro(int *valor)
{
    char linha[100];

    if (fgets(linha, sizeof linha, stdin) == NULL)
    {
        return 0;
    }
    // quando a linha ñ cabe no vetor, descarte o resto e rejeite
    if (strchr(linha, '\n') == NULL && !feof(stdin))
    {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
        }
        return 0;
    }
    char *fim;

    errno = 0;
    long numero = strtol(linha, &fim, 10);

    if (fim == linha || errno == ERANGE || numero < INT_MIN || numero > INT_MAX)
    {
        return 0;
    }
    while (isspace((unsigned char)*fim))
    {
        fim++;
    }
    if (*fim != '\0')
    {
        return 0;
    }
    *valor = (int)numero;
    return 1;
}

void atenderVenda(struct NoProduto *inicio)
{
    int codigo;
    printf("digite o codigo do product: ");
    if (lerInteiro(&codigo) != 1)
    {
        printf("digite um codigo inteiro\n");
        return;
    }
    struct Produto *escolhido = buscarProdutoPorCodigo(inicio, codigo);
    if (escolhido == NULL)
    {
        printf("produto nao encontrado\n");
        return;
    }

    int quantidadePedida;
    printf("quantas unidades de %s cê quer? ", escolhido->nome);
    if (lerInteiro(&quantidadePedida) != 1)
    {
        printf("digite um numero inteiro\n");
    }
    else
    {
        venderProduto(escolhido, quantidadePedida);
    }
    printf("estoque de %s: %d unidades\n", escolhido->nome, escolhido->quantidade);
}

int lerLinha(char texto[], int tamanho)
{
    if (fgets(texto, tamanho, stdin) == NULL)
    {
        return 0;
    }

    char *quebra = strchr(texto, '\n');
    if (quebra != NULL)
    {
        *quebra = '\0';
        return 1;
    }

    // Se só faltou ler o Enter, o texto coube.
    int c = getchar();
    if (c == '\n' || (c == EOF && !ferror(stdin)))
    {
        return 1;
    }

    // Se sobrou texto, descarte o restante da linha.
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
    return 0;
}

int lerPreco(double *preco)
{
    char texto[100];
    char *fim;

    if (!lerLinha(texto, sizeof texto))
    {
        return 0;
    }

    errno = 0;
    double valor = strtod(texto, &fim);

    if (fim == texto || errno == ERANGE || !isfinite(valor) || valor <= 0)
    {
        return 0;
    }

    while (isspace((unsigned char)*fim))
    {
        fim++;
    }

    if (*fim != '\0')
    {
        return 0;
    }

    *preco = valor;
    return 1;
}

void cadastrarProduto(struct NoProduto **inicio)
{
    struct Produto produto = {0};

    printf("Código: ");
    if (!lerInteiro(&produto.codigo) || produto.codigo <= 0)
    {
        printf("Digite um código inteiro positivo.\n");
        return;
    }

    if (buscarProdutoPorCodigo(*inicio, produto.codigo) != NULL)
    {
        printf("Esse código já está cadastrado.\n");
        return;
    }

    printf("Nome: ");
    if (!lerLinha(produto.nome, sizeof produto.nome) ||
        produto.nome[strspn(produto.nome, " \t\r\v\f")] == '\0')
    {
        printf("Digite um nome preenchido de até 49 bytes.\n");
        return;
    }

    printf("Preço (use ponto, ex.: 4.50): ");
    if (!lerPreco(&produto.preco))
    {
        printf("Digite um preço válido maior que zero.\n");
        return;
    }

    printf("Quantidade inicial: ");
    if (!lerInteiro(&produto.quantidade) || produto.quantidade < 0)
    {
        printf("Digite uma quantidade inteira maior ou igual a zero.\n");
        return;
    }

    if (inserirProduto(inicio, produto))
    {
        printf("Produto cadastrado.\n");
    }
    else
    {
        printf("Não foi possível cadastrar o produto.\n");
    }
}

void editarProduto(struct NoProduto *inicio)
{
    int codigo;
    printf("codigo do produto que deseja editar");
    if (!lerInteiro(&codigo))
    {
        printf("digite um código inteiro");
        return;
    }
    struct Produto *produto = buscarProdutoPorCodigo(inicio, codigo);
    if (produto == NULL)
    {
        printf("produto não encontrado\n");
        return;
    }
    mostrarProduto(*produto);
    double novoPreco;
    int novaQuantidade;

    printf("novo preço(use ponto, ex.:4.50): ");
    if (!lerPreco(&novoPreco))
    {
        printf("digite um valor válido maior que zero\n");
        return;
    }
    printf("Nova quantidade total em estoque: ");
    if (!lerInteiro(&novaQuantidade) || novaQuantidade < 0)
    {
        printf("Digite uma quantidade inteira maior ou igual a zero.\n");
        return;
    }

    produto->preco = novoPreco;
    produto->quantidade = novaQuantidade;
    printf("Produto atualizado.\n");
}

void removerProduto(struct NoProduto **inicio)
{
    int codigo;

    printf("Código do produto a remover: ");
    if (!lerInteiro(&codigo) || codigo <= 0)
    {
        printf("Digite um código inteiro positivo.\n");
        return;
    }

    if (removerProdutoPorCodigo(inicio, codigo))
    {
        printf("Produto removido.\n");
    }
    else
    {
        printf("Produto não encontrado.\n");
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    struct Produto pastel = {1, "Pastel", 2.00, 10};
    struct Produto beiju = {2, "beiju", 3.00, 6};

    struct NoProduto *inicio = NULL;

    if (!inserirProduto(&inicio, beiju) || !inserirProduto(&inicio, pastel))
    {
        printf("Não foi possível criar o estoque.\n");
        liberarLista(inicio);
        return 1;
    }

    while (1)
    {
        int opcao;
        printf("\n1-listar produtos\n");
        printf("2-vender produto\n");
        printf("3-cadastrar produto\n");
        printf("4-editar produto\n");
        printf("5-remover produto\n");
        printf("6-estatísticas do estoque\n");
        printf("0-sair\n");
        printf("escolha: ");

        if (lerInteiro(&opcao) != 1)
        {
            if (feof(stdin) || ferror(stdin))
            {
                break;
            }
            printf("digite umnumero inteiro\n");
            continue;
        }
        if (opcao == 0)
        {
            break;
        }
        else if (opcao == 1)
        {
            listarProdutos(inicio);
        }
        else if (opcao == 2)
        {
            atenderVenda(inicio);
        }
        else if (opcao == 3)
        {
            cadastrarProduto(&inicio);
        }
        else if (opcao == 4)
        {
            editarProduto(inicio);
        }
        else if (opcao == 5)
        {
            removerProduto(&inicio);
        }
        else if (opcao == 6)
        {
            mostrarEstatisticas(inicio);
        }
        else
        {
            printf("opcao invalida\n");
        }
    }

    liberarLista(inicio);

    return 0;
}
