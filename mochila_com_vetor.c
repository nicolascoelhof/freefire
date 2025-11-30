#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Para medir tempo (opcional) e usar rand() se necessário

// --- Constantes ---
#define MAX_ITENS 10
#define NOME_MAX 30
#define TIPO_MAX 20

// --- Estruturas de Dados Comuns ---

// 1. Struct Item: Dados que ambas as estruturas armazenarão
typedef struct {
    char nome[NOME_MAX];
    char tipo[TIPO_MAX];
    int quantidade;
} Item;

// --- Estrutura da Lista Encadeada ---

// 2. Struct No: Representa um nó na lista encadeada
typedef struct No {
    Item dados;             // Armazena os dados do Item
    struct No *proximo;     // Ponteiro para o próximo nó na lista
} No;

// --- Variaveis Globais e Contadores ---

// Vetor (Lista Sequencial)
Item mochilaVetor[MAX_ITENS];
int contadorVetor = 0;
int vetorEstaOrdenado = 0; // Flag para indicar se o vetor está pronto para busca binária

// Lista Encadeada (Inicia com NULL)
No *mochilaLista = NULL;

// Contador para análise de desempenho
long long contadorComparacoes = 0;

// --- Prototipos de Funcoes Auxiliares ---
void limparBuffer();
void exibirMenuPrincipal();
void exibirMenuVetor();
void exibirMenuLista();
void imprimirComparacoes(const char* tipoBusca);

// --- Prototipos de Funcoes para VETOR (Lista Sequencial) ---
void inserirItemVetor();
void removerItemVetor();
void listarItensVetor();
void buscarSequencialVetor();
void ordenarVetor();
void buscarBinariaVetor();

// --- Prototipos de Funcoes para LISTA ENCADEADA (Estrutura Dinâmica) ---
void inserirItemLista();
void removerItemLista();
void listarItensLista();
void buscarSequencialLista();
void liberarLista(No *head);


// --- FUNCAO PRINCIPAL ---
int main() {
    int opcaoPrincipal, opcaoSub;
    
    printf("📊 Comparacao de Estruturas de Inventario (Vetor vs Lista Encadeada) 📊\n");

    do {
        exibirMenuPrincipal();
        if (scanf("%d", &opcaoPrincipal) != 1) {
            opcaoPrincipal = -1;
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcaoPrincipal) {
            case 1: // Operacoes no Vetor
                do {
                    exibirMenuVetor();
                    if (scanf("%d", &opcaoSub) != 1) {
                        opcaoSub = -1;
                        limparBuffer();
                        continue;
                    }
                    limparBuffer();

                    // Reseta o contador para cada operacao de busca
                    contadorComparacoes = 0;

                    switch (opcaoSub) {
                        case 1: inserirItemVetor(); break;
                        case 2: removerItemVetor(); break;
                        case 3: listarItensVetor(); break;
                        case 4: buscarSequencialVetor(); break;
                        case 5: ordenarVetor(); break;
                        case 6: buscarBinariaVetor(); break;
                        case 0: break; // Volta ao menu principal
                        default: printf("Opcao invalida.\n");
                    }
                } while (opcaoSub != 0);
                break;

            case 2: // Operacoes na Lista Encadeada
                do {
                    exibirMenuLista();
                    if (scanf("%d", &opcaoSub) != 1) {
                        opcaoSub = -1;
                        limparBuffer();
                        continue;
                    }
                    limparBuffer();

                    // Reseta o contador para cada operacao de busca
                    contadorComparacoes = 0;

                    switch (opcaoSub) {
                        case 1: inserirItemLista(); break;
                        case 2: removerItemLista(); break;
                        case 3: listarItensLista(); break;
                        case 4: buscarSequencialLista(); break;
                        case 0: break; // Volta ao menu principal
                        default: printf("Opcao invalida.\n");
                    }
                } while (opcaoSub != 0);
                break;

            case 0:
                printf("\nEncerrando o sistema. Liberando memoria da lista encadeada...\n");
                liberarLista(mochilaLista); // Libera memória alocada dinamicamente
                break;
            default:
                printf("Opcao invalida. Escolha 1, 2 ou 0.\n");
        }
    } while (opcaoPrincipal != 0);

    return 0;
}

// --- FUNCOES AUXILIARES E MENUS ---

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void exibirMenuPrincipal() {
    printf("\n--- Escolha a Estrutura ---\n");
    printf("1. Mochila com VETOR (Lista Sequencial)\n");
    printf("2. Mochila com LISTA ENCADEADA (Estrutura Dinamica)\n");
    printf("0. Sair\n");
    printf("Opcao: ");
}

void exibirMenuVetor() {
    printf("\n--- Mochila VETOR (Slots: %d/%d) ---\n", contadorVetor, MAX_ITENS);
    printf("1. Inserir Item\n");
    printf("2. Remover Item\n");
    printf("3. Listar Itens\n");
    printf("4. Buscar Item (Sequencial)\n");
    printf("5. Ordenar por Nome (Bubble Sort)\n");
    printf("6. Buscar Item (BINARIA) [%s]\n", vetorEstaOrdenado ? "PRONTA" : "ORDENE PRIMEIRO");
    printf("0. Voltar ao Menu Principal\n");
    printf("Opcao: ");
}

void exibirMenuLista() {
    printf("\n--- Mochila LISTA ENCADEADA ---\n");
    printf("1. Inserir Item\n");
    printf("2. Remover Item\n");
    printf("3. Listar Itens\n");
    printf("4. Buscar Item (Sequencial)\n");
    printf("0. Voltar ao Menu Principal\n");
    printf("Opcao: ");
}

void imprimirComparacoes(const char* tipoBusca) {
    printf("Resultado da Busca %s: %lld comparac%s.\n", 
           tipoBusca, 
           contadorComparacoes,
           contadorComparacoes == 1 ? "ao" : "oes"
           );
}

// ====================================================================
// === IMPLEMENTACOES PARA VETOR (LISTA SEQUENCIAL) ===
// ====================================================================

// Insercao no final
void inserirItemVetor() {
    if (contadorVetor >= MAX_ITENS) {
        printf("🚨 Vetor Cheio. Maximo de %d itens atingido. 🚨\n", MAX_ITENS);
        return;
    }
    
    Item *novo = &mochilaVetor[contadorVetor];
    
    printf("\nNome: "); fgets(novo->nome, NOME_MAX, stdin); novo->nome[strcspn(novo->nome, "\n")] = 0;
    printf("Tipo: "); fgets(novo->tipo, TIPO_MAX, stdin); novo->tipo[strcspn(novo->tipo, "\n")] = 0;
    printf("Quantidade: "); scanf("%d", &novo->quantidade); limparBuffer();
    
    contadorVetor++;
    vetorEstaOrdenado = 0; // Insercao desordena o vetor
    printf("✅ Item inserido no vetor.\n");
}

// Remocao sequencial (custo de realocação)
void removerItemVetor() {
    if (contadorVetor == 0) { printf("Vetor vazio.\n"); return; }
    
    char nomeBusca[NOME_MAX];
    printf("\nNome do item a remover: "); fgets(nomeBusca, NOME_MAX, stdin); nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    
    int indiceRemover = -1;
    for (int i = 0; i < contadorVetor; i++) {
        if (strcasecmp(mochilaVetor[i].nome, nomeBusca) == 0) {
            indiceRemover = i;
            break;
        }
    }

    if (indiceRemover != -1) {
        // Realocação: Mover os itens subsequentes para a esquerda
        for (int i = indiceRemover; i < contadorVetor - 1; i++) {
            mochilaVetor[i] = mochilaVetor[i + 1]; 
        }
        contadorVetor--;
        vetorEstaOrdenado = 0;
        printf("✅ Item '%s' removido do vetor.\n", nomeBusca);
    } else {
        printf("❌ Item nao encontrado.\n");
    }
}

// Listagem (acesso direto)
void listarItensVetor() {
    printf("\n--- ITENS NO VETOR (Lista Sequencial) ---\n");
    if (contadorVetor == 0) { printf("  [Vetor Vazio]\n"); return; }
    for (int i = 0; i < contadorVetor; i++) {
        printf(" %d. %s | Tipo: %s | Qtd: %d\n", i + 1, mochilaVetor[i].nome, mochilaVetor[i].tipo, mochilaVetor[i].quantidade);
    }
    printf("-----------------------------------------\n");
}

// Busca O(n)
void buscarSequencialVetor() {
    if (contadorVetor == 0) { printf("Vetor vazio.\n"); return; }
    
    char nomeBusca[NOME_MAX];
    printf("\nNome do item a buscar: "); fgets(nomeBusca, NOME_MAX, stdin); nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    
    int encontrado = 0;
    for (int i = 0; i < contadorVetor; i++) {
        contadorComparacoes++; // Conta cada comparacao de nome
        if (strcasecmp(mochilaVetor[i].nome, nomeBusca) == 0) {
            printf("🔍 Item '%s' encontrado na posicao %d.\n", nomeBusca, i + 1);
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) {
        printf("❌ Item nao encontrado apos busca sequencial.\n");
    }
    imprimirComparacoes("Sequencial");
}

// Ordenação (Bubble Sort)
void ordenarVetor() {
    if (contadorVetor <= 1) { printf("Vetor com 0 ou 1 item, ja ordenado.\n"); return; }
    
    Item temp;
    // Bubble Sort
    for (int i = 0; i < contadorVetor - 1; i++) {
        for (int j = 0; j < contadorVetor - 1 - i; j++) {
            // Compara os nomes. Se o item atual for "maior" que o próximo, troca.
            if (strcasecmp(mochilaVetor[j].nome, mochilaVetor[j + 1].nome) > 0) {
                temp = mochilaVetor[j];
                mochilaVetor[j] = mochilaVetor[j + 1];
                mochilaVetor[j + 1] = temp;
            }
        }
    }
    vetorEstaOrdenado = 1;
    printf("✅ Vetor ordenado com sucesso por nome.\n");
    listarItensVetor();
}

// Busca O(log n)
void buscarBinariaVetor() {
    if (!vetorEstaOrdenado) {
        printf("🚨 ERRO: O vetor deve ser ORDENADO antes de usar Busca Binaria.\n");
        return;
    }
    if (contadorVetor == 0) { printf("Vetor vazio.\n"); return; }

    char nomeBusca[NOME_MAX];
    printf("\nNome do item a buscar (Binaria): "); fgets(nomeBusca, NOME_MAX, stdin); nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    
    int esquerda = 0;
    int direita = contadorVetor - 1;
    int encontrado = 0;
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        int resultadoComparacao;
        
        contadorComparacoes++; // Conta cada comparação
        resultadoComparacao = strcasecmp(mochilaVetor[meio].nome, nomeBusca);
        
        if (resultadoComparacao == 0) {
            printf("🔍 Item '%s' encontrado na posicao %d (Busca Binaria).\n", nomeBusca, meio + 1);
            encontrado = 1;
            break;
        } else if (resultadoComparacao < 0) {
            esquerda = meio + 1; // Busca na metade direita
        } else {
            direita = meio - 1; // Busca na metade esquerda
        }
    }

    if (!encontrado) {
        printf("❌ Item nao encontrado apos busca binaria.\n");
    }
    imprimirComparacoes("Binaria");
}

// ====================================================================
// === IMPLEMENTACOES PARA LISTA ENCADEADA (Estrutura Dinâmica) ===
// ====================================================================

// Insercao no final (O(n)) ou no inicio (O(1)) - Usando inserção no início para O(1)
void inserirItemLista() {
    // Aloca memória dinamicamente para o novo nó
    No *novoNo = (No*)malloc(sizeof(No)); 
    if (novoNo == NULL) {
        printf("🚨 ERRO: Falha na alocacao de memoria.\n");
        return;
    }

    printf("\nNome: "); fgets(novoNo->dados.nome, NOME_MAX, stdin); novoNo->dados.nome[strcspn(novoNo->dados.nome, "\n")] = 0;
    printf("Tipo: "); fgets(novoNo->dados.tipo, TIPO_MAX, stdin); novoNo->dados.tipo[strcspn(novoNo->dados.tipo, "\n")] = 0;
    printf("Quantidade: "); scanf("%d", &novoNo->dados.quantidade); limparBuffer();
    
    // Inserção no início da lista (O(1))
    novoNo->proximo = mochilaLista; 
    mochilaLista = novoNo;

    printf("✅ Item inserido na lista encadeada (alocado dinamicamente).\n");
}

// Remocao (O(n)) - Necessita de ponteiro anterior
void removerItemLista() {
    if (mochilaLista == NULL) { printf("Lista vazia.\n"); return; }
    
    char nomeBusca[NOME_MAX];
    printf("\nNome do item a remover: "); fgets(nomeBusca, NOME_MAX, stdin); nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    
    No *atual = mochilaLista;
    No *anterior = NULL;

    // Busca o nó a ser removido (O(n))
    while (atual != NULL) {
        if (strcasecmp(atual->dados.nome, nomeBusca) == 0) {
            break; // Nó encontrado
        }
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("❌ Item nao encontrado na lista.\n");
        return;
    }

    // Remocao:

    if (anterior == NULL) {
        // 1. Remocao do PRIMEIRO nó (Head)
        mochilaLista = atual->proximo;
    } else {
        // 2. Remocao de um nó no meio ou no fim
        anterior->proximo = atual->proximo;
    }

    free(atual); // Libera a memória do nó removido
    printf("✅ Item '%s' removido e memoria liberada.\n", nomeBusca);
}

// Listagem (O(n))
void listarItensLista() {
    printf("\n--- ITENS NA LISTA ENCADEADA ---\n");
    if (mochilaLista == NULL) { printf("  [Lista Vazia]\n"); return; }
    
    No *atual = mochilaLista;
    int i = 1;
    // Percorre a lista seguindo o ponteiro 'proximo' até encontrar NULL
    while (atual != NULL) {
        printf(" %d. %s | Tipo: %s | Qtd: %d\n", i++, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
    }
    printf("--------------------------------\n");
}

// Busca O(n)
void buscarSequencialLista() {
    if (mochilaLista == NULL) { printf("Lista vazia.\n"); return; }

    char nomeBusca[NOME_MAX];
    printf("\nNome do item a buscar: "); fgets(nomeBusca, NOME_MAX, stdin); nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    
    No *atual = mochilaLista;
    int posicao = 1;
    int encontrado = 0;
    
    while (atual != NULL) {
        contadorComparacoes++; // Conta cada comparação de nome
        if (strcasecmp(atual->dados.nome, nomeBusca) == 0) {
            printf("🔍 Item '%s' encontrado na posicao %d.\n", nomeBusca, posicao);
            encontrado = 1;
            break;
        }
        atual = atual->proximo;
        posicao++;
    }

    if (!encontrado) {
        printf("❌ Item nao encontrado apos busca sequencial.\n");
    }
    imprimirComparacoes("Sequencial");
}

// Liberação de memória
void liberarLista(No *head) {
    No *atual = head;
    No *proximo;
    // Percorre a lista liberando nó por nó
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
}