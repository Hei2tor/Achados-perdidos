#include <stdio.h>
#include <stdlib.h>
#include "achados.h"

// Descarta o restante da entrada para não atrapalhar a próxima leitura.
// Static limita a visibilidade da função a este arquivo.
static void limparBuffer(void)
{
    int ch;

    ch = getchar();
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
}

// Lê texto com espaços usando fgets e respeita o limite do vetor.
// Troca o \n por \0 para finalizar a string.
void lerString(char *destino, int tamanho)
{
    int i;

    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    i = 0;
    while (destino[i] != '\0' && destino[i] != '\n') {
        i++;
    }

    if (destino[i] == '\n') {
        destino[i] = '\0';
    } else {
        limparBuffer();
    }
}

// Lê um inteiro, confere os limites e repete se for inválido.
int lerInteiro(const char *mensagem, int min, int max)
{
    int valor;
    int lidos;
    int valido;

    valido = 0;
    do {
        printf("%s", mensagem);
        lidos = scanf("%d", &valor);

        if (lidos == EOF) {
            return min;
        }

        limparBuffer();

        if (lidos != 1) {
            printf("Entrada inválida, digite um número.\n");
        } else if (valor < min || valor > max) {
            printf("Valor inválido, digite entre %d e %d.\n", min, max);
        } else {
            valido = 1;
        }
    } while (valido == 0);

    return valor;
}

// Valida a data usando um vetor de dias por mês e o ano bissexto.
Data lerData(void)
{
    Data d;
    int diasNoMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int bissexto;
    int maximoDoMes;

    do {
        d.dia = lerInteiro("Dia: ", 1, 31);
        d.mes = lerInteiro("Mês: ", 1, 12);
        d.ano = lerInteiro("Ano: ", 2000, 2100);

        // Bissexto: divisível por 4 e não por 100, ou divisível por 400.
        if ((d.ano % 4 == 0 && d.ano % 100 != 0) || d.ano % 400 == 0) {
            bissexto = 1;
        } else {
            bissexto = 0;
        }

        // Mês menos 1 porque os índices do vetor começam em 0.
        maximoDoMes = diasNoMes[d.mes - 1];

        if (d.mes == 2 && bissexto == 1) {
            maximoDoMes = 29;
        }

        if (d.dia > maximoDoMes) {
            printf("Data inválida, esse mês não tem esse dia.\n");
        }
    } while (d.dia > maximoDoMes);

    return d;
}

// Mostra as opções. A main executa a opção escolhida.
void exibirMenu(void)
{
    printf("\n===== ACHADOS E PERDIDOS =====\n");
    printf("1 - Cadastrar item\n");
    printf("2 - Listar todos os itens\n");
    printf("3 - Listar por categoria\n");
    printf("4 - Buscar por descrição\n");
    printf("5 - Editar item\n");
    printf("6 - Registrar devolução\n");
    printf("7 - Remover item\n");
    printf("8 - Relatório por categoria\n");
    printf("0 - Sair\n");
}

// Usa malloc para reservar memória para os itens.
// Não precisa de calloc porque só acessa posições preenchidas.
int inicializarCadastro(Cadastro *c, int capacidadeInicial)
{
    if (capacidadeInicial <= 0) {
        capacidadeInicial = 4;
    }

    c->itens = malloc(capacidadeInicial * sizeof(Item));

    if (c->itens == NULL) {
        printf("Erro ao alocar memória.\n");
        c->quantidade = 0;
        c->capacidade = 0;
        return 0;
    }

    c->quantidade = 0;
    c->capacidade = capacidadeInicial;
    c->proximoCodigo = 1;
    return 1;
}

// Dobra a capacidade com realloc, preservando os dados.
// Exemplo: no quinto item, passa de 4 para 8.
int aumentarCapacidade(Cadastro *c)
{
    int novaCapacidade;
    Item *novo;

    if (c->capacidade == 0) {
        novaCapacidade = 4;
    } else {
        novaCapacidade = c->capacidade * 2;
    }

    // Ponteiro temporário protege o endereço original se realloc falhar.
    novo = realloc(c->itens, novaCapacidade * sizeof(Item));

    if (novo == NULL) {
        printf("Erro ao alocar memória.\n");
        return 0;
    }

    c->itens = novo;
    c->capacidade = novaCapacidade;

    return 1;
}

// Libera a memória com free, coloca o ponteiro em NULL e zera os contadores.
void liberarCadastro(Cadastro *c)
{
    free(c->itens);

    c->itens = NULL;

    c->quantidade = 0;
    c->capacidade = 0;
}

// Converte o número da categoria em nome.
// Categoria menos 1 ajusta o índice; static mantém o vetor durante a execução.
const char *nomeCategoria(int categoria)
{
    static const char *nomes[NUM_CATEGORIAS] = {"Eletrônicos", "Documentos", "Roupas e acessórios", "Chaves", "Material escolar", "Outros"};

    if (categoria < 1 || categoria > NUM_CATEGORIAS) {
        return "Desconhecida";
    } else {
        return nomes[categoria - 1];
    }
}

// Recebe uma cópia do item e mostra seus dados sem alterar o original.
void exibirItem(Item item)
{
    printf("----------------------------------------\n");
    printf("Código: %d\n", item.codigo);
    printf("Descrição: %s\n", item.descricao);

    printf("Categoria: %s\n", nomeCategoria(item.categoria));
    printf("Local: %s\n", item.local);

    printf("Data: %02d/%02d/%04d\n", item.dataRegistro.dia, item.dataRegistro.mes, item.dataRegistro.ano);

    if (item.status == 1) {
        printf("Situação: Devolvido\n");
    } else {
        printf("Situação: Aguardando dono\n");
    }
}

// Percorre os itens cadastrados e chama exibirItem para cada um.
void listarItens(Item itens[], int qtd)
{
    int i;

    if (qtd == 0) {
        printf("Nenhum item encontrado.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        exibirItem(itens[i]);
    }

    printf("Total: %d item(ns).\n", qtd);
}

// Percorre o vetor e mostra apenas os itens da categoria escolhida.
void listarPorCategoria(Item itens[], int qtd, int categoria)
{
    int i;
    int encontrados = 0;

    for (i = 0; i < qtd; i++) {
        if (itens[i].categoria == categoria) {
            exibirItem(itens[i]);
            encontrados = encontrados + 1;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum item encontrado na categoria %s.\n", nomeCategoria(categoria));
    } else {
        printf("Total: %d item(ns) na categoria %s.\n", encontrados, nomeCategoria(categoria));
    }
}

// Rejeita texto vazio ou com ponto e vírgula, que separa os campos do arquivo.
static int textoValido(const char *s)
{
    int i;

    if (s[0] == '\0') {
        return 0;
    }

    for (i = 0; s[i] != '\0'; i++) {
        if (s[i] == ';') {
            return 0;
        }
    }

    return 1;
}

// Confere o espaço, lê e valida os dados, gera o código e insere o item.
void cadastrarItem(Cadastro *c)
{
    Item novo;
    int i;

    // Se o vetor estiver cheio, aumenta a capacidade antes de cadastrar.
    if (c->quantidade == c->capacidade) {
        if (aumentarCapacidade(c) == 0) {
            printf("Não foi possível cadastrar.\n");
            return;
        }
    }

    do {
        printf("Descrição: ");
        lerString(novo.descricao, MAX_DESC);
        if (textoValido(novo.descricao) == 0) {
            printf("Descrição inválida: não pode ser vazia nem ter ';'.\n");
        }
    } while (textoValido(novo.descricao) == 0);

    for (i = 1; i <= NUM_CATEGORIAS; i++) {
        printf("%d - %s\n", i, nomeCategoria(i));
    }
    novo.categoria = lerInteiro("Categoria: ", 1, NUM_CATEGORIAS);

    do {
        printf("Local: ");
        lerString(novo.local, MAX_LOCAL);
        if (textoValido(novo.local) == 0) {
            printf("Local inválido: não pode ser vazio nem ter ';'.\n");
        }
    } while (textoValido(novo.local) == 0);

    novo.dataRegistro = lerData();

    // Começa aguardando dono, atribui o código e ocupa a primeira posição livre.
    // Depois aumenta a quantidade de itens.
    novo.status = 0;

    novo.codigo = c->proximoCodigo;
    c->proximoCodigo = c->proximoCodigo + 1;

    c->itens[c->quantidade] = novo;
    c->quantidade = c->quantidade + 1;

    printf("Item cadastrado com o código %d.\n", novo.codigo);
}

// Abre em modo w para gravar os dados atuais, uma linha por item.
// Os campos são separados por ponto e vírgula.
int salvarArquivo(const Cadastro *c)
{
    FILE *arq;
    int i;

    arq = fopen(ARQUIVO_DADOS, "w");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo para salvar.\n");
        return 0;
    }

    for (i = 0; i < c->quantidade; i++) {
        fprintf(arq, "%d;%s;%d;%s;%d;%d;%d;%d\n",
                c->itens[i].codigo,
                c->itens[i].descricao,
                c->itens[i].categoria,
                c->itens[i].local,
                c->itens[i].dataRegistro.dia,
                c->itens[i].dataRegistro.mes,
                c->itens[i].dataRegistro.ano,
                c->itens[i].status);
    }

    fclose(arq);
    printf("Dados salvos.\n");
    return 1;
}

// Abre em modo r, lê cada linha com fgets e separa os campos com sscanf.
// Insere os registros recuperados no vetor.
int carregarArquivo(Cadastro *c)
{
    FILE *arq;
    char linha[256];
    Item it;
    int lidos;
    int maiorCodigo;

    maiorCodigo = 0;

    arq = fopen(ARQUIVO_DADOS, "r");
    if (arq == NULL) {
        printf("Arquivo de dados não encontrado. Começando com o cadastro vazio.\n");
        return 1;
    }

    while (fgets(linha, 256, arq) != NULL) {
        // Limita a descrição a 99 bytes e o local a 59, reservando espaço para \0.
        lidos = sscanf(linha, "%d;%99[^;];%d;%59[^;];%d;%d;%d;%d",
                       &it.codigo,
                       it.descricao,
                       &it.categoria,
                       it.local,
                       &it.dataRegistro.dia,
                       &it.dataRegistro.mes,
                       &it.dataRegistro.ano,
                       &it.status);

        if (lidos != 8) {
            printf("Linha inválida ignorada.\n");
        } else {
            if (c->quantidade == c->capacidade) {
                if (aumentarCapacidade(c) == 0) {
                    fclose(arq);
                    return 0;
                }
            }

            c->itens[c->quantidade] = it;
            c->quantidade = c->quantidade + 1;

            if (it.codigo > maiorCodigo) {
                maiorCodigo = it.codigo;
            }
        }
    }

    fclose(arq);

    // Soma 1 ao maior código carregado para não repetir os códigos existentes.
    c->proximoCodigo = maiorCodigo + 1;

    printf("%d itens carregados.\n", c->quantidade);
    return 1;
}

// Busca o código e retorna o índice ou -1 se não encontrar.
// Zero é um índice válido, por isso não indica erro.
int buscarPorCodigo(Item itens[], int qtd, int codigo)
{
    int i;
    int posicao;

    posicao = -1;

    for (i = 0; i < qtd; i++) {
        if (itens[i].codigo == codigo) {
            posicao = i;
        }
    }

    return posicao;
}

// Usa strstr para buscar um trecho da descrição e exibir os resultados.
void buscarPorDescricao(Item itens[], int qtd, const char *termo)
{
    int i;
    int encontrados = 0;

    if (termo[0] == '\0') {
        printf("Digite algum texto para buscar.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        if (strstr(itens[i].descricao, termo) != NULL) {
            exibirItem(itens[i]);
            encontrados = encontrados + 1;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum item encontrado com esse texto.\n");
    } else {
        printf("Total: %d item(ns) encontrado(s).\n", encontrados);
    }
}

// Recebe o endereço do item para alterar os dados originais.
// Mantém código e status.
void editarItem(Item *item)
{
    char texto[MAX_DESC];
    int categoria;
    int i;
    int opcao;

    exibirItem(*item);

    printf("Nova descrição (Enter para manter): ");
    lerString(texto, MAX_DESC);
    if (texto[0] != '\0') {
        if (textoValido(texto) == 1) {
            // strcpy copia a string validada; strstr procura um trecho.
            strcpy(item->descricao, texto);
        } else {
            printf("Descrição não pode ter ';'. Mantida a anterior.\n");
        }
    }

    for (i = 1; i <= NUM_CATEGORIAS; i++) {
        printf("%d - %s\n", i, nomeCategoria(i));
    }
    categoria = lerInteiro("Nova categoria (0 para manter): ", 0, NUM_CATEGORIAS);
    if (categoria != 0) {
        item->categoria = categoria;
    }

    printf("Novo local (Enter para manter): ");
    lerString(texto, MAX_LOCAL);
    if (texto[0] != '\0') {
        if (textoValido(texto) == 1) {
            // Copia o novo local após validar o texto.
            strcpy(item->local, texto);
        } else {
            printf("Local não pode ter ';'. Mantido o anterior.\n");
        }
    }

    opcao = lerInteiro("Alterar a data? 1 - Sim, 0 - Não: ", 0, 1);
    if (opcao == 1) {
        item->dataRegistro = lerData();
    }

    printf("Item atualizado.\n");
    exibirItem(*item);
}

// Busca o item e muda o status para 1 se ainda estiver pendente.
// Mantém o registro para o histórico e o relatório.
void registrarDevolucao(Cadastro *c)
{
    int codigo;
    int indice;

    if (c->quantidade == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    codigo = lerInteiro("Código do item devolvido: ", 1, 1000000);
    indice = buscarPorCodigo(c->itens, c->quantidade, codigo);

    if (indice == -1) {
        printf("Item não encontrado.\n");
    } else if (c->itens[indice].status == 1) {
        printf("Este item já foi devolvido.\n");
    } else {
        exibirItem(c->itens[indice]);
        c->itens[indice].status = 1;
        printf("Devolução registrada.\n");
    }
}

// Busca o item, pede confirmação, desloca os seguintes e diminui a quantidade.
void removerItem(Cadastro *c)
{
    int codigo;
    int indice;
    int confirma;
    int i;

    if (c->quantidade == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    codigo = lerInteiro("Código do item a remover: ", 1, 1000000);
    indice = buscarPorCodigo(c->itens, c->quantidade, codigo);

    if (indice == -1) {
        printf("Item não encontrado.\n");
        return;
    }

    exibirItem(c->itens[indice]);
    confirma = lerInteiro("Confirmar remoção? 1 - Sim, 0 - Não: ", 0, 1);

    if (confirma == 0) {
        printf("Remoção cancelada.\n");
    } else {
        // Desloca os itens para preencher a posição removida.
        // Mantém a capacidade para reutilizar o espaço.
        for (i = indice; i < c->quantidade - 1; i++) {
            c->itens[i] = c->itens[i + 1];
        }
        c->quantidade = c->quantidade - 1;
        printf("Item removido.\n");
    }
}

// Matriz 6x2: linhas são categorias; coluna 0 é aguardando, 1 é devolvido.
void relatorioPorCategoria(Item itens[], int qtd)
{
    int contagem[NUM_CATEGORIAS][2];
    int i;
    int j;
    int cat;
    int totalAguardando;
    int totalDevolvidos;

    if (qtd == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    // Zera todos os contadores antes de contar os itens.
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        for (j = 0; j < 2; j++) {
            contagem[i][j] = 0;
        }
    }

    for (i = 0; i < qtd; i++) {
        cat = itens[i].categoria;
        if (cat >= 1 && cat <= NUM_CATEGORIAS) {
            if (itens[i].status == 0 || itens[i].status == 1) {
                // Categoria menos 1 indica a linha; status indica a coluna.
                // Soma 1 na posição correspondente.
                contagem[cat - 1][itens[i].status] = contagem[cat - 1][itens[i].status] + 1;
            }
        }
    }

    printf("===== RELATÓRIO POR CATEGORIA =====\n");
    printf("%-22s | %10s | %10s | %5s\n", "Categoria", "Aguardando", "Devolvidos", "Total");

    totalAguardando = 0;
    totalDevolvidos = 0;
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        printf("%-22s | %10d | %10d | %5d\n", nomeCategoria(i + 1), contagem[i][0], contagem[i][1], contagem[i][0] + contagem[i][1]);
        totalAguardando = totalAguardando + contagem[i][0];
        totalDevolvidos = totalDevolvidos + contagem[i][1];
    }

    printf("%-22s | %10d | %10d | %5d\n", "Total", totalAguardando, totalDevolvidos, totalAguardando + totalDevolvidos);
}
