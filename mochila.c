#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Constantes ---
#define MAX_ITENS 10 // Capacidade máxima da mochila
#define NOME_MAX 30
#define TIPO_MAX 20

// --- 1. Criacao da struct ---
// Estrutura de dados composta para representar um item no inventário.
typedef struct {
    char nome[NOME_MAX];      // Nome do item (ex: Faca, Kit Médico)
    char tipo[TIPO_MAX];      // Tipo do item (ex: arma, cura, munição)
    int quantidade;           // Quantidade deste item
} Item;

// --- Variaveis Globais (para simplificar a passagem de dados) ---
// O vetor de structs que representa a mochila
Item mochila[MAX_ITENS]; 
// Contador de itens atualmente na mochila
int contadorItens = 0;

// --- Prototipos de Funcoes ---
void exibirMenu();
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void limparBuffer();
int buscarIndice(const char* nomeBusca);

// --- Funcao Principal (main) ---
int main() {
    int opcao;

    printf("📦 Sistema de Inventario (Mochila) - Limite: %d itens 📦\n", MAX_ITENS);

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; // Força tratamento de erro
            printf("Erro: Entrada invalida. Tente novamente.\n");
            limparBuffer();
            continue;
        }
        limparBuffer(); // Limpar buffer apos a leitura do inteiro

        switch (opcao) {
            case 1:
                inserirItem();
                break;
            case 2:
                removerItem();
                break;
            case 3:
                listarItens();
                break;
            case 4:
                buscarItem();
                break;
            case 0:
                printf("\nSalvando inventario e encerrando o sistema...\n");
                break;
            default:
                printf("Opcao nao reconhecida. Tente novamente.\n");
        }
        
    } while (opcao != 0);

    return 0;
}

// --- Implementacao de Funcoes Auxiliares ---

/**
 * @brief Limpa o buffer de entrada do teclado apos scanf.
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Exibe o menu de opcoes para o jogador.
 */
void exibirMenu() {
    printf("\n--- Mochila do Sobrevivente ---\n");
    printf("1. Coletar (Cadastrar Item)\n");
    printf("2. Descartar (Remover Item)\n");
    printf("3. Inspecionar (Listar Itens)\n");
    printf("4. Procurar (Buscar Item)\n");
    printf("0. Sair do Inventario\n");
    printf("Escolha uma acao: ");
}

/**
 * @brief Busca sequencialmente um item pelo nome.
 * @param nomeBusca O nome do item a ser procurado.
 * @return O índice do item na mochila, ou -1 se não encontrado.
 */
int buscarIndice(const char* nomeBusca) {
    // Uso de laço for para percorrer a lista sequencial (vetor)
    for (int i = 0; i < contadorItens; i++) {
        // strcasecmp compara strings sem diferenciar maiúsculas/minúsculas (se disponível)
        // Se strcasecmp não estiver disponível, use strcmp
        if (strcasecmp(mochila[i].nome, nomeBusca) == 0) {
            return i; // Item encontrado
        }
    }
    return -1; // Item não encontrado
}

// --- 2. Cadastro de itens ---
/**
 * @brief Adiciona um novo item à mochila (vetor de structs).
 */
void inserirItem() {
    if (contadorItens >= MAX_ITENS) {
        printf("🚨 Inventario Cheio! Descarte itens antes de coletar mais. (Max: %d) 🚨\n", MAX_ITENS);
        return;
    }

    // Acessa o proximo espaco vazio na mochila
    Item *novoItem = &mochila[contadorItens]; 

    printf("\n--- Coletar Novo Item ---\n");

    // Cadastro do Nome
    printf("Nome do Item (max %d): ", NOME_MAX - 1);
    fgets(novoItem->nome, NOME_MAX, stdin);
    // Remove o '\n' (newline) capturado por fgets
    novoItem->nome[strcspn(novoItem->nome, "\n")] = 0; 
    
    // Cadastro do Tipo
    printf("Tipo (ex: arma, cura, municao - max %d): ", TIPO_MAX - 1);
    fgets(novoItem->tipo, TIPO_MAX, stdin);
    novoItem->tipo[strcspn(novoItem->tipo, "\n")] = 0;

    // Cadastro da Quantidade
    printf("Quantidade: ");
    if (scanf("%d", &novoItem->quantidade) != 1 || novoItem->quantidade <= 0) {
        printf("Quantidade invalida. Insercao cancelada.\n");
        limparBuffer();
        return;
    }
    limparBuffer(); // Limpa o buffer para futuras leituras

    // Atualiza o contador após o sucesso da inserção
    contadorItens++;
    printf("✅ Item '%s' adicionado a mochila!\n", novoItem->nome);
    listarItens();
}

// --- 3. Remocao de itens ---
/**
 * @brief Remove um item da mochila pelo nome, realocando os itens restantes.
 */
void removerItem() {
    if (contadorItens == 0) {
        printf("⚠️ Mochila vazia. Nada para descartar.\n");
        return;
    }
    
    char nomeBusca[NOME_MAX];
    printf("\n--- Descartar Item ---\n");
    printf("Nome do item a ser descartado: ");
    fgets(nomeBusca, NOME_MAX, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    int indiceRemover = buscarIndice(nomeBusca);

    if (indiceRemover == -1) {
        printf("❌ Item '%s' nao encontrado na mochila.\n", nomeBusca);
        return;
    }

    // Lógica de remoção em lista sequencial: 
    // Mover todos os itens subsequentes uma posicao para trás
    for (int i = indiceRemover; i < contadorItens - 1; i++) {
        // Copia a struct do proximo item para a posicao atual
        mochila[i] = mochila[i + 1]; 
    }

    // Diminui o contador de itens
    contadorItens--;
    printf("✅ Item '%s' descartado com sucesso!\n", nomeBusca);
    listarItens();
}

// --- 4. Listagem dos itens ---
/**
 * @brief Exibe todos os itens atualmente armazenados na mochila.
 */
void listarItens() {
    printf("\n--- Inventario Atual (Slots: %d/%d) ---\n", contadorItens, MAX_ITENS);
    
    if (contadorItens == 0) {
        printf("  [Mochila Vazia. Colete itens!] \n");
        printf("--------------------------------------\n");
        return;
    }

    // Uso de laço for para percorrer a lista
    for (int i = 0; i < contadorItens; i++) {
        printf(" %d. Nome: %s\t | Tipo: %s\t | Qtd: %d\n", 
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
    printf("--------------------------------------\n");
}

// --- 5. Busca sequencial ---
/**
 * @brief Permite ao jogador buscar e exibir os dados de um item.
 */
void buscarItem() {
    if (contadorItens == 0) {
        printf("⚠️ Mochila vazia. Nada para procurar.\n");
        return;
    }
    
    char nomeBusca[NOME_MAX];
    printf("\n--- Procurar Item ---\n");
    printf("Nome do item que deseja buscar: ");
    fgets(nomeBusca, NOME_MAX, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    int indiceEncontrado = buscarIndice(nomeBusca);

    if (indiceEncontrado == -1) {
        printf("❌ Item '%s' nao encontrado na mochila.\n", nomeBusca);
    } else {
        Item *item = &mochila[indiceEncontrado];
        printf("\n🔍 ITEM ENCONTRADO na posicao %d:\n", indiceEncontrado + 1);
        printf("  Nome: %s\n", item->nome);
        printf("  Tipo: %s\n", item->tipo);
        printf("  Quantidade: %d\n", item->quantidade);
        printf("-----------------------\n");
    }
}