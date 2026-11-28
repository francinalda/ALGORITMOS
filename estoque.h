#ifndef ESTOQUE_H
#define ESTOQUE_H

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

void mostrarProduto(struct Produto produto);
void listarProdutos(struct NoProduto *inicio);
struct Produto *buscarProdutoPorCodigo(struct NoProduto *inicio, int codigo);
int inserirProduto(struct NoProduto **inicio, struct Produto produto);
void liberarLista(struct NoProduto *inicio);

int removerProdutoPorCodigo(struct NoProduto **inicio, int codigo);
void mostrarEstatisticas(const struct NoProduto *inicio);


#endif