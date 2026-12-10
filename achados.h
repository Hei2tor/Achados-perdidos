#ifndef ACHADOS_H
#define ACHADOS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define os limites dos textos, as categorias e o nome do arquivo.
#define MAX_DESC 100
#define MAX_LOCAL 60
#define NUM_CATEGORIAS 6
#define ARQUIVO_DADOS "itens.txt"

// Struct homogênea: dia, mês e ano são todos int.
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

// Struct heterogênea: guarda os dados do objeto.
// Status 0: aguardando dono. Status 1: devolvido.
typedef struct Item {
    int codigo;
    char descricao[MAX_DESC];
    int categoria;
    char local[MAX_LOCAL];
    Data dataRegistro;
    int status;
} Item;

// Controla o vetor dinâmico.
// Quantidade: itens ocupados. Capacidade: espaço reservado.
// ProximoCodigo: identificador do próximo item.
typedef struct Cadastro {
    Item *itens;
    int quantidade;
    int capacidade;
    int proximoCodigo;
} Cadastro;

// Declara as funções para permitir seu uso em outros arquivos.
void lerString(char *destino, int tamanho);

int lerInteiro(const char *mensagem, int min, int max);

Data lerData(void);

void exibirMenu(void);

int inicializarCadastro(Cadastro *c, int capacidadeInicial);

int aumentarCapacidade(Cadastro *c);

void liberarCadastro(Cadastro *c);

const char *nomeCategoria(int categoria);

void exibirItem(Item item);

void listarItens(Item itens[], int qtd);

void listarPorCategoria(Item itens[], int qtd, int categoria);

void cadastrarItem(Cadastro *c);

int salvarArquivo(const Cadastro *c);

int carregarArquivo(Cadastro *c);

int buscarPorCodigo(Item itens[], int qtd, int codigo);

void buscarPorDescricao(Item itens[], int qtd, const char *termo);

void editarItem(Item *item);

void registrarDevolucao(Cadastro *c);

void removerItem(Cadastro *c);

void relatorioPorCategoria(Item itens[], int qtd);

#endif
