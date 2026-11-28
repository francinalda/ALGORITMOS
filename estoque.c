#include "estoque.h"
#include <stdio.h>
#include <stdlib.h>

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

int removerProdutoPorCodigo(struct NoProduto **inicio, int codigo)
{
    struct NoProduto *anterior = NULL;
    struct NoProduto *atual = *inicio;

    while (atual != NULL && atual->produto.codigo != codigo)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL)
    {
        return 0;
    }

    if (anterior == NULL)
    {
        *inicio = atual->proximo;
    }
    else
    {
        anterior->proximo = atual->proximo;
    }

    free(atual);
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

void mostrarEstatisticas(const struct NoProduto *inicio)
{
    size_t totalProdutos = 0;
    long long totalUnidades = 0;
    double valorTotal = 0.0;

    const struct NoProduto *atual = inicio;
    while (atual != NULL)
    {
        totalProdutos++;
        totalUnidades += atual->produto.quantidade;
        valorTotal += atual->produto.preco * atual->produto.quantidade;
        atual = atual->proximo;
    }

    printf("Produtos cadastrados: %zu\n", totalProdutos);
    printf("Total de unidades: %lld\n", totalUnidades);
    printf("Valor total em estoque: R$ %.2f\n", valorTotal);
}