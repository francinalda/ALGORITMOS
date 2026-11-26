#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

struct Produto
{
    int codigo;
    char nome[50];
    double preco;
    int quantidade;
};

struct NoProduto
{
    struct Produto produto;
    struct NoProduto *proximo;
};

void mostrarProduto(struct Produto produto)
{
    printf("codigo: %d\n", produto.codigo);
    printf("produto: %s\n", produto.nome);
    printf("Preço: R$ %.2f\n", produto.preco);
    printf("quantidade: %d unidades\n", produto.quantidade);
}

void listarProdutos(struct NoProduto *inicio)
{
    struct NoProduto *atual = inicio;
    while (atual != NULL)
    {
        mostrarProduto(atual->produto);
        printf("\n");
        atual = atual->proximo;
    }
}

struct Produto *buscarProdutoPorCodigo(struct NoProduto *inicio, int codigo)
{
    struct NoProduto *atual = inicio;
    while (atual != NULL)
    {
        if (atual->produto.codigo == codigo)
        {
            return &atual->produto;
        }
        atual = atual->proximo;
    }
    return NULL;
}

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

int inserirProduto(struct NoProduto **inicio, struct Produto produto)
{
    struct NoProduto *novo = malloc(sizeof *novo);

    if (novo == NULL)
    {
        return 0;
    }

    novo->produto = produto;
    novo->proximo = *inicio;
    *inicio = novo;
    return 1;
}

void liberarLista(struct NoProduto *inicio)
{
    while (inicio != NULL)
    {
        struct NoProduto *proximo = inicio->proximo;
        free(inicio);
        inicio = proximo;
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
        else
        {
            printf("opcao invalida\n");
        }
    }

    liberarLista(inicio);

    return 0;
}
