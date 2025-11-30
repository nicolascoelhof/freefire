#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Para clock() e medição de tempo

// --- Constantes ---
#define MAX_COMPONENTES 20
#define NOME_MAX 30
#define TIPO_MAX 20
#define CHAVE_BUSCA "Chip Central" // Componente-chave para ativação da torre

// --- Estrutura de Dados ---
typedef struct {
    char nome[NOME_MAX];      // Ex: "Chip Central"
    char tipo[TIPO_MAX];      // Ex: "Controle", "Suporte"
    int prioridade;           // De 1 (baixa) a 10 (alta)
} Componente;

// --- Variaveis Globais de Desempenho ---
long long contadorComparacoes = 0;
clock_t tempoInicial, tempoFinal;
double tempoExecucao;

// --- Prototipos de Funcoes ---
void limparBuffer();
void exibirMenu();
void cadastrarComponentes(Componente lista[], int *tamanho);
void mostrarComponentes(const Componente lista[], int tamanho);

// Funções de Ordenação
void bubbleSortNome(Componente lista[], int tamanho);
void insertionSortTipo(Componente lista[], int tamanho);
void selectionSortPrioridade(Componente lista[], int tamanho);

// Funções de Busca
void buscaBinariaPorNome(const Componente lista[], int tamanho, const char* nomeBusca);

// Função de Medição
void medirEExecutar(void (*algoritmo)(Componente[], int), Componente lista[], int tamanho);

// --- FUNCAO PRINCIPAL ---
int main() {
    // Inicializa a lista de componentes
    Componente componentes[MAX_COMPONENTES];
    int tamanho = 0;
    int opcao;
    
    printf("🗼 Módulo de Montagem e Priorizacao da Torre de Fuga 🗼\n");

    // 1. Entrada dos Dados
    cadastrarComponentes(componentes, &tamanho);
    
    // Confirma se o cadastro foi realizado antes de entrar no loop
    if (tamanho == 0) {
        printf("Nenhum componente cadastrado. Encerrando o programa.\n");
        return 0;
    }

    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            opcao = -1; 
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: // Bubble Sort por Nome
                medirEExecutar(bubbleSortNome, componentes, tamanho);
                break;
            case 2: // Insertion Sort por Tipo
                medirEExecutar(insertionSortTipo, componentes, tamanho);
                break;
            case 3: // Selection Sort por Prioridade
                medirEExecutar(selectionSortPrioridade, componentes, tamanho);
                break;
            case 4: // Busca Binária por Nome
                // Verifica se o vetor está ordenado por NOME (pré-requisito da Busca Binária)
                printf("\n--- Busca Binaria ---\n");
                // Como só o Bubble Sort ordena por nome, verificamos a última ordenação.
                // Na prática, o jogador deve rodar a Opcao 1 antes.
                printf("⚠️ Certifique-se de ter ordenado por NOME (Opcao 1) antes de buscar!\n");
                buscaBinariaPorNome(componentes, tamanho, CHAVE_BUSCA);
                break;
            case 5: // Exibir Lista
                mostrarComponentes(componentes, tamanho);
                break;
            case 0:
                printf("\nDecisao final tomada. Fuga concluida ou abandonada. Encerrando...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
        
    } while (opcao != 0);

    return 0;
}

// --- FUNCOES AUXILIARES E INTERFACE ---

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void exibirMenu() {
    printf("\n--- Plano Estrategico de Montagem ---\n");
    printf("Componentes cadastrados: %d\n", MAX_COMPONENTES);
    printf("1. Estrategia por NOME (Bubble Sort)\n");
    printf("2. Estrategia por TIPO (Insertion Sort)\n");
    printf("3. Estrategia por PRIORIDADE (Selection Sort)\n");
    printf("---------------------------------------\n");
    printf("4. LOCALIZAR CHIP CENTRAL (Busca Binaria)\n");
    printf("5. Mostrar Estado Atual da Lista\n");
    printf("0. Sair\n");
    printf("Escolha sua Estrategia (Opcao): ");
}

/**
 * @brief Cadastra os componentes (simplesmente preenche o vetor com dados de exemplo).
 * Para fins de teste e desempenho, usamos um vetor fixo de 20 itens.
 */
void cadastrarComponentes(Componente lista[], int *tamanho) {
    printf("\n--- Cadastrando Componentes Finais (Simulacao) ---\n");
    
    // Dados de exemplo para garantir que todos os algoritmos possam ser testados
    Componente dadosIniciais[] = {
        {"Cabo Primario", "Suporte", 4},
        {"Chip Central", "Controle", 10}, // Item-chave
        {"Reator Termico", "Propulsao", 8},
        {"Painel Lateral", "Suporte", 3},
        {"Injetor Fuel", "Propulsao", 7},
        {"Sensor Optico", "Controle", 9},
        {"Estrutura Base", "Suporte", 2},
        {"Fusivel", "Controle", 5},
        {"Valvula Eletrica", "Propulsao", 6},
        {"Fonte Auxiliar", "Suporte", 1},
        // 10 itens duplicados com pequenas alteracoes para testes maiores
        {"Z-Trava", "Suporte", 4},
        {"Eletrodo", "Controle", 10}, 
        {"Motor Aux", "Propulsao", 8},
        {"Apoio", "Suporte", 3},
        {"Bomba Liquida", "Propulsao", 7},
        {"Camera", "Controle", 9},
        {"Suporte", "Suporte", 2},
        {"Relé", "Controle", 5},
        {"Vazão", "Propulsao", 6},
        {"Bateria", "Suporte", 1}
    };
    
    int numIniciais = sizeof(dadosIniciais) / sizeof(dadosIniciais[0]);
    
    if (numIniciais > MAX_COMPONENTES) numIniciais = MAX_COMPONENTES;

    for (int i = 0; i < numIniciais; i++) {
        lista[i] = dadosIniciais[i];
    }
    
    *tamanho = numIniciais;
    printf("✅ %d Componentes cadastrados e prontos para a montagem!\n", *tamanho);
}

/**
 * @brief Exibe a lista formatada de componentes.
 */
void mostrarComponentes(const Componente lista[], int tamanho) {
    printf("\n--- Lista de Componentes (%d Itens) ---\n", tamanho);
    if (tamanho == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }
    printf(" NOME (Chave) \t\t TIPO \t\t PRIORIDADE\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < tamanho; i++) {
        printf(" %-20s \t %-10s \t %d\n", lista[i].nome, lista[i].tipo, lista[i].prioridade);
    }
    printf("--------------------------------------------------\n");
}

/**
 * @brief Função que mede o tempo e o desempenho de um algoritmo de ordenação.
 * @param algoritmo Ponteiro para a função de ordenação a ser executada.
 */
void medirEExecutar(void (*algoritmo)(Componente[], int), Componente lista[], int tamanho) {
    // Faz uma cópia da lista para que a ordenação não afete medições subsequentes (opcional, mas boa prática)
    Componente copiaLista[MAX_COMPONENTES];
    memcpy(copiaLista, lista, tamanho * sizeof(Componente));

    contadorComparacoes = 0;
    
    tempoInicial = clock(); // Inicia a contagem de tempo
    algoritmo(copiaLista, tamanho); // Executa o algoritmo
    tempoFinal = clock();   // Para a contagem

    tempoExecucao = (double)(tempoFinal - tempoInicial) / CLOCKS_PER_SEC;

    printf("\n--- Resultado da Estrategia (%s) ---\n", 
           (algoritmo == bubbleSortNome) ? "Bubble Sort por Nome" :
           (algoritmo == insertionSortTipo) ? "Insertion Sort por Tipo" : "Selection Sort por Prioridade");
    
    printf("📋 Componentes Montados (Ordem Estrategica): \n");
    mostrarComponentes(copiaLista, tamanho);

    printf("\n--- Analise de Desempenho ---\n");
    printf("⏳ Tempo de Execucao (s): %.6f\n", tempoExecucao);
    printf("🧮 Comparacoes Realizadas: %lld\n", contadorComparacoes);
}

// ====================================================================
// === ALGORITMOS DE ORDENACAO ===
// ====================================================================

/**
 * @brief Ordena componentes por NOME usando Bubble Sort.
 * @param lista Lista de Componentes a ser ordenada.
 */
void bubbleSortNome(Componente lista[], int tamanho) {
    Componente temp;
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - 1 - i; j++) {
            contadorComparacoes++; // Comparações de nomes
            // Compara os nomes. Se o item atual for "maior" (depois no alfabeto), troca.
            if (strcasecmp(lista[j].nome, lista[j + 1].nome) > 0) {
                temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }
    // Após esta ordenação, a busca binária por nome é válida.
}

/**
 * @brief Ordena componentes por TIPO usando Insertion Sort.
 * @param lista Lista de Componentes a ser ordenada.
 */
void insertionSortTipo(Componente lista[], int tamanho) {
    for (int i = 1; i < tamanho; i++) {
        Componente chave = lista[i];
        int j = i - 1;

        // Move os elementos maiores que a chave para a direita
        while (j >= 0) {
            contadorComparacoes++; // Comparações de tipos
            if (strcasecmp(lista[j].tipo, chave.tipo) > 0) {
                 lista[j + 1] = lista[j];
                 j = j - 1;
            } else {
                break; // Encontrou a posição correta
            }
        }
        lista[j + 1] = chave;
    }
}

/**
 * @brief Ordena componentes por PRIORIDADE (decrescente) usando Selection Sort.
 * @param lista Lista de Componentes a ser ordenada.
 */
void selectionSortPrioridade(Componente lista[], int tamanho) {
    int max_idx;
    Componente temp;
    
    for (int i = 0; i < tamanho - 1; i++) {
        max_idx = i;
        // Encontra o item de maior prioridade na parte não ordenada
        for (int j = i + 1; j < tamanho; j++) {
            contadorComparacoes++; // Comparações de inteiros (prioridade)
            // Queremos ordem decrescente (do maior para o menor)
            if (lista[j].prioridade > lista[max_idx].prioridade) {
                max_idx = j;
            }
        }
        
        // Troca o elemento de maior prioridade encontrado com o elemento atual
        if (max_idx != i) {
            temp = lista[i];
            lista[i] = lista[max_idx];
            lista[max_idx] = temp;
        }
    }
}

// ====================================================================
// === ALGORITMO DE BUSCA ===
// ====================================================================

/**
 * @brief Realiza busca binária otimizada por NOME (requer lista ordenada por nome).
 * @param lista Lista de Componentes (deve estar ordenada por nome).
 * @param nomeBusca Nome do componente chave a ser localizado.
 */
void buscaBinariaPorNome(const Componente lista[], int tamanho, const char* nomeBusca) {
    // Clonamos a lista para realizar a busca no estado atual
    Componente listaAtual[MAX_COMPONENTES];
    memcpy(listaAtual, lista, tamanho * sizeof(Componente));

    // Para garantir a funcionalidade da busca binária:
    // Devemos garantir que o vetor esteja ordenado por nome ANTES. 
    // Vamos rodar a ordenação do bubble sort internamente APENAS para a busca, 
    // mas não medimos o tempo/comparações, pois o objetivo é medir a busca.
    // O jogador deve rodar a Opção 1 para ter a lista ordenada.
    
    // Simplesmente rodamos o algoritmo O(n^2) para garantir o requisito de ordenação:
    bubbleSortNome(listaAtual, tamanho); // Zera o contador e ordena a cópia
    contadorComparacoes = 0; // Resetamos o contador para contar SÓ a busca

    printf("\n[Executando Busca Binaria no vetor ordenado por Nome...]\n");

    int esquerda = 0;
    int direita = tamanho - 1;
    int encontrado = 0;

    tempoInicial = clock(); // Inicia a contagem de tempo
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        int resultadoComparacao;
        
        contadorComparacoes++; // Conta cada comparação de nome
        resultadoComparacao = strcasecmp(listaAtual[meio].nome, nomeBusca);
        
        if (resultadoComparacao == 0) {
            printf("\n🚨 CHAVE ENCONTRADA! 🚨\n");
            printf("Componente-Chave: %s (Prioridade: %d)\n", nomeBusca, listaAtual[meio].prioridade);
            printf("Montagem da Torre DESTRANCADA!\n");
            encontrado = 1;
            break;
        } else if (resultadoComparacao < 0) {
            esquerda = meio + 1; // Busca na metade direita
        } else {
            direita = meio - 1; // Busca na metade esquerda
        }
    }

    tempoFinal = clock();
    tempoExecucao = (double)(tempoFinal - tempoInicial) / CLOCKS_PER_SEC;

    if (!encontrado) {
        printf("❌ Componente-Chave '%s' nao encontrado.\n", nomeBusca);
    }
    
    printf("\n--- Analise da Busca ---\n");
    printf("⏳ Tempo de Execucao (s): %.6f\n", tempoExecucao);
    printf("🧮 Comparacoes Realizadas: %lld\n", contadorComparacoes);
}