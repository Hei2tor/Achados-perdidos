#include "achados.h"

#define OPCAO_MAX 8

int main(void)
{
    Cadastro cad;
    int opcao;
    int categoria;
    int codigo;
    int indice;
    int i;
    char termo[MAX_DESC];

    // Reserva espaço para 4 itens e carrega os dados anteriores.
    if (inicializarCadastro(&cad, 4) == 0) {
        return 1;
    }

    carregarArquivo(&cad);

    // Repete o menu até a opção 0. O switch chama a função escolhida.
    do {
        exibirMenu();
        opcao = lerInteiro("Escolha uma opção: ", 0, OPCAO_MAX);

        switch (opcao) {
        case 1:
            cadastrarItem(&cad);
            break;
        case 2:
            listarItens(cad.itens, cad.quantidade);
            break;
        case 3:
            for (i = 1; i <= NUM_CATEGORIAS; i++) {
                printf("%d - %s\n", i, nomeCategoria(i));
            }
            categoria = lerInteiro("Categoria: ", 1, NUM_CATEGORIAS);
            listarPorCategoria(cad.itens, cad.quantidade, categoria);
            break;
        case 4:
            printf("Termo da busca: ");
            lerString(termo, MAX_DESC);
            buscarPorDescricao(cad.itens, cad.quantidade, termo);
            break;
        case 5:
            codigo = lerInteiro("Código: ", 1, 1000000);
            indice = buscarPorCodigo(cad.itens, cad.quantidade, codigo);

            if (indice == -1) {
                printf("Item não encontrado.\n");
            } else {
                // Passa o endereço do item para editar o registro original.
                editarItem(&cad.itens[indice]);
            }
            break;
        case 6:
            registrarDevolucao(&cad);
            break;
        case 7:
            removerItem(&cad);
            break;
        case 8:
            relatorioPorCategoria(cad.itens, cad.quantidade);
            break;
        case 0:
            printf("Salvando e saindo...\n");
            break;
        }
    } while (opcao != 0);

    // Salva os dados na saída normal e libera a memória dinâmica.
    salvarArquivo(&cad);
    liberarCadastro(&cad);
    return 0;
}
