/*
Bruno Elie Albanese Hayek - RA: 10389776
Bruno Gustavo Rocha – RA: 10400926
Natália de Fátima Teixeira - RA:10395853
Roberto Rinco Silveira - RA: 10403243
Xuan Zhu – RA: 10401714
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h> // Para usar funções como memcpy e memset
#include <stdbool.h>
#include <math.h>

// Estruturas de dados para representar o grafo
typedef struct aresta {
    int outroExtr; // Vértice conectado por esta aresta
    int distancia; // Peso ou custo associado à aresta
    struct aresta *prox; // Ponteiro para a próxima aresta na lista
} Aresta;

typedef struct vertice {
    int nome; // Identificador do vértice
    int heuristica; // Valor heurístico usado no algoritmo A*
    Aresta *prim; // Ponteiro para a primeira aresta da lista de adjacências
} Vert;

// Protótipos de funções para manipulação do grafo e auxiliares
void criaGrafo(Vert **G, int ordem);
void destroiGrafo(Vert **G, int ordem);
int incluiNovaAresta(Vert G[], int ordem, int v1, int v2, int distancia);
void imprimeGrafo(Vert G[], int ordem);
int *alocaVetor(int tamanho);
void liberaVetor(int *vetor);

// Funções auxiliares para manipulação de vetores dinâmicos
int *alocaVetor(int tamanho) {
    // Aloca memória para um vetor de inteiros e inicializa com zeros
    int *vetor = (int *)malloc(tamanho * sizeof(int));
    if (vetor != NULL) {
        memset(vetor, 0, tamanho * sizeof(int));
    }
    return vetor;
}

void liberaVetor(int *vetor) {
    // Libera a memória alocada para o vetor
    free(vetor);
}

// Criação de um grafo
void criaGrafo(Vert **G, int ordem) {
    // Aloca memória para um grafo com um número especificado de vértices
    *G = (Vert *)malloc(ordem * sizeof(Vert));
    for (int i = 1; i < ordem; i++) {
        (*G)[i].nome = i;
        (*G)[i].prim = NULL; // Inicializa a lista de adjacências como vazia
    }
}

// Liberação de memória de um grafo
void destroiGrafo(Vert **G, int ordem) {
    // Libera todas as arestas de cada vértice e, em seguida, o próprio grafo
    for (int i = 1; i < ordem; i++) {
        Aresta *a = (*G)[i].prim;
        while (a) {
            Aresta *temp = a;
            a = a->prox;
            free(temp);
        }
    }
    free(*G);
}

// Adição de uma nova aresta entre dois vértices
int incluiNovaAresta(Vert G[], int ordem, int v1, int v2, int distancia) {
    // Verifica se os vértices são válidos
    if (v1 < 0 || v1 >= ordem || v2 < 0 || v2 >= ordem) return 0;

    // Cria e adiciona a aresta na lista de adjacências do vértice v1
    Aresta *A1 = (Aresta *)malloc(sizeof(Aresta));
    A1->outroExtr = v2;
    A1->distancia = distancia;
    A1->prox = G[v1].prim;
    G[v1].prim = A1;

    // Adiciona a aresta reversa em v2 se os vértices forem diferentes
    if (v1 != v2) {
        Aresta *A2 = (Aresta *)malloc(sizeof(Aresta));
        A2->outroExtr = v1;
        A2->distancia = distancia;
        A2->prox = G[v2].prim;
        G[v2].prim = A2;
    }
    return 1;
}

// Lista os vértices do grafo
void listaLocais(Vert G[], int ordem) {
    printf("\nLocais disponíveis na região:\n");
    for (int i = 1; i < ordem; i++) {
        printf("Local v%d\n", G[i].nome);
    }
}

// Exibe a lista de adjacência de cada vértice do grafo
void imprimeGrafo(Vert G[], int ordem) {
    printf("\nGrafo - Lista de Adjacência:\n");
    for (int i = 1; i < ordem; i++) {
        printf("v%d -> ", i);
        Aresta *a = G[i].prim;
        if (!a) {
            printf("(sem conexões)");
        } else {
            while (a) {
                printf("v%d ", a->outroExtr);
                a = a->prox;
            }
        }
        printf("\n");
    }
}

// Converte uma string no formato "vN" para o índice numérico correspondente
int converteVertice(const char *input) {
    if (input[0] != 'v') {
        printf("Erro: o formato deve ser 'vN'.\n");
        exit(EXIT_FAILURE);
    }
    return atoi(input + 1);
}

// Estruturas auxiliares e funções para o algoritmo A*
// Representação de nós na fila de prioridade
typedef struct no {
    int vertice;          // Vértice associado ao nó
    int custo;            // Custo acumulado até este nó
    int estimativa;       // Estimativa total (custo + heurística)
    struct no *prox;      // Próximo nó na fila
} No;

// Inicializa uma fila de prioridade vazia
No *inicializaFila() {
    return NULL;
}

// Insere um nó na fila de prioridade, mantendo a ordem pela estimativa
void insereFila(No **fila, int vertice, int custo, int estimativa) {
    No *novo = (No *)malloc(sizeof(No));
    novo->vertice = vertice;
    novo->custo = custo;
    novo->estimativa = estimativa;
    novo->prox = NULL;

    if (*fila == NULL || (*fila)->estimativa > estimativa) {
        novo->prox = *fila;
        *fila = novo;
    } else {
        No *atual = *fila;
        while (atual->prox && atual->prox->estimativa <= estimativa) {
            atual = atual->prox;
        }
        novo->prox = atual->prox;
        atual->prox = novo;
    }
}

// Remove o nó com menor estimativa da fila de prioridade
No *removeFila(No **fila) {
    if (*fila == NULL) return NULL;
    No *temp = *fila;
    *fila = (*fila)->prox;
    return temp;
}

// Função recursiva para exibir a árvore gerada pelo algoritmo A*
void exibeArvoreHierarquica(int atual, int *anterior, int ordem, int nivel) {
    for (int i = 0; i < nivel; i++) {
        printf("  ");
    }
    printf("v%d\n", atual);

    for (int i = 1; i < ordem; i++) {
        if (anterior[i] == atual) {
            exibeArvoreHierarquica(i, anterior, ordem, nivel + 1);
        }
    }
}

void algoritmoAEstrela(Vert G[], int ordem, int origem, int destino, bool exibirDetalhes) {
    // Inicialização dos vetores de controle: visitado, distância e anterior.
    int *visitado = alocaVetor(ordem);
    int *distancia = alocaVetor(ordem);
    int *anterior = alocaVetor(ordem);
    int custoAtual;

    // Configuração inicial: define as distâncias como "infinitas" e o vetor "anterior" como -1 (sem predecessores).
    for (int i = 1; i < ordem; i++) {
        distancia[i] = INT_MAX;
        anterior[i] = -1;
    }

    // A distância inicial do vértice de origem para ele mesmo é zero.
    distancia[origem] = 0;

    // Inicialização da fila de prioridade com o vértice de origem.
    No *fila = inicializaFila();
    insereFila(&fila, origem, 0, G[origem].heuristica);

    // Loop principal do algoritmo: processa a fila enquanto houver vértices a explorar.
    while (fila != NULL) {
        // Remove o próximo nó da fila com menor custo estimado (custo acumulado + heurística).
        No *atual = removeFila(&fila);
        int u = atual->vertice;
        custoAtual = atual->custo;
        free(atual);

        // Verifica se o vértice já foi visitado. Se sim, pula para o próximo.
        if (visitado[u]) continue;
        visitado[u] = 1;

        // Exibe informações detalhadas sobre o vértice atual, se solicitado.
        if (exibirDetalhes) {
            printf("\nVisitando v%d (Custo Atual: %d)\n", u, custoAtual);
        }

        // Se o destino foi alcançado, encerra o processamento.
        if (u == destino) break;

        // Itera sobre os vizinhos do vértice atual.
        Aresta *adj = G[u].prim;
        while (adj != NULL) {
            int v = adj->outroExtr;
            int novoCusto = distancia[u] + adj->distancia;

            // Atualiza a distância e o predecessor se o novo custo for menor que o atual.
            if (!visitado[v] && novoCusto < distancia[v]) {
                distancia[v] = novoCusto;
                anterior[v] = u;
                insereFila(&fila, v, novoCusto, novoCusto + G[v].heuristica);

                // Exibe os detalhes da atualização, se solicitado.
                if (exibirDetalhes) {
                    printf("  Atualizando v%d:\n", v);
                    printf("    Custo acumulado: %d\n", novoCusto);
                    printf("    Estimativa total (custo + heuristica): %d\n", novoCusto + G[v].heuristica);
                }
            }

            adj = adj->prox;
        }
    }

    // Exibe o caminho mais curto e a distância total.
    printf("\nCaminho mais curto:\n");
    int atual = destino;
    int total = 0;
    while (atual != -1) {
        printf("v%d <- ", atual);
        if (anterior[atual] != -1) {
            // Calcula a distância total com base nas arestas visitadas.
            Aresta *adj = G[anterior[atual]].prim;
            while (adj && adj->outroExtr != atual) {
                adj = adj->prox;
            }
            total += adj->distancia;
        }
        atual = anterior[atual];
    }
    printf("\nDistancia total: %d\n", total);

    // Exibe a árvore gerada pelo algoritmo, se solicitado.
    if (exibirDetalhes) {
        printf("\nArvore gerada pelo A* (arestas exploradas):\n");
        exibeArvoreHierarquica(origem, anterior, ordem, 0);
    }

    // Liberação de memória alocada dinamicamente.
    liberaVetor(visitado);
    liberaVetor(distancia);
    liberaVetor(anterior);
}

int main() {
    Vert *G; 
    int ordemG = 40; // Número total de vértices do grafo.
    char origemStr[3];
    char destinoStr[3];
    int origem;
    int destino;
    int escolha;
    bool exibirDetalhes;

    // Inicializa o grafo com a quantidade de vértices especificada.
    criaGrafo(&G, ordemG);

    // Define as distâncias heurísticas para cada um dos vértices
    G[1].heuristica = 2100;
    G[2].heuristica = 2000;
    G[3].heuristica = 2100;
    G[4].heuristica = 2000;
    G[5].heuristica = 1900;
    G[6].heuristica = 1900;
    G[7].heuristica = 1900;
    G[8].heuristica = 1800;
    G[9].heuristica = 1800;
    G[10].heuristica = 1700;
    G[11].heuristica = 1900;
    G[12].heuristica = 1600;
    G[13].heuristica = 1700;
    G[14].heuristica = 1800;
    G[15].heuristica = 1700;
    G[16].heuristica = 1600;
    G[17].heuristica = 1500;
    G[18].heuristica = 1600;
    G[19].heuristica = 1700;
    G[20].heuristica = 1600;
    G[21].heuristica = 1800;
    G[22].heuristica = 1800;
    G[23].heuristica = 1700;
    G[24].heuristica = 1700;
    G[25].heuristica = 1800;
    G[26].heuristica = 1800;
    G[27].heuristica = 1800;
    G[28].heuristica = 1900;
    G[29].heuristica = 1900;
    G[30].heuristica = 2000;
    G[31].heuristica = 1900;
    G[32].heuristica = 1800;
    G[33].heuristica = 1800;
    G[34].heuristica = 1900;
    G[35].heuristica = 2000;
    G[36].heuristica = 2000;
    G[37].heuristica = 2100;
    G[38].heuristica = 2100;
    G[39].heuristica = 2000;

    // Define as arestas do grafo
    incluiNovaAresta(G, ordemG, 1, 2, 300);
    incluiNovaAresta(G, ordemG, 1, 38, 900);
    incluiNovaAresta(G, ordemG, 2, 3, 140);
    incluiNovaAresta(G, ordemG, 2, 5, 100);
    incluiNovaAresta(G, ordemG, 3, 4, 45);
    incluiNovaAresta(G, ordemG, 4, 6, 75);
    incluiNovaAresta(G, ordemG, 4, 7, 60);
    incluiNovaAresta(G, ordemG, 5, 6, 110);
    incluiNovaAresta(G, ordemG, 5, 8, 75);
    incluiNovaAresta(G, ordemG, 6, 9, 100);
    incluiNovaAresta(G, ordemG, 7, 10, 90);
    incluiNovaAresta(G, ordemG, 7, 14, 350);
    incluiNovaAresta(G, ordemG, 8, 9, 65);
    incluiNovaAresta(G, ordemG, 8, 11, 120);
    incluiNovaAresta(G, ordemG, 9, 10, 80);
    incluiNovaAresta(G, ordemG, 9, 11, 210);
    incluiNovaAresta(G, ordemG, 10, 12, 140);
    incluiNovaAresta(G, ordemG, 10, 13, 160);
    incluiNovaAresta(G, ordemG, 11, 15, 100);
    incluiNovaAresta(G, ordemG, 12, 13, 130);
    incluiNovaAresta(G, ordemG, 12, 17, 70);
    incluiNovaAresta(G, ordemG, 13, 14, 190);
    incluiNovaAresta(G, ordemG, 14, 19, 100);
    incluiNovaAresta(G, ordemG, 15, 16, 55);
    incluiNovaAresta(G, ordemG, 15, 22, 190);
    incluiNovaAresta(G, ordemG, 15, 33, 400);
    incluiNovaAresta(G, ordemG, 16, 17, 60);
    incluiNovaAresta(G, ordemG, 16, 20, 140);
    incluiNovaAresta(G, ordemG, 17, 18, 180);
    incluiNovaAresta(G, ordemG, 17, 20, 140);
    incluiNovaAresta(G, ordemG, 18, 19, 280);
    incluiNovaAresta(G, ordemG, 18, 24, 350);
    incluiNovaAresta(G, ordemG, 19, 25, 200);
    incluiNovaAresta(G, ordemG, 19, 32, 350);
    incluiNovaAresta(G, ordemG, 20, 23, 75);
    incluiNovaAresta(G, ordemG, 21, 23, 240);
    incluiNovaAresta(G, ordemG, 21, 26, 200);
    incluiNovaAresta(G, ordemG, 21, 27, 220);
    incluiNovaAresta(G, ordemG, 22, 26, 200);
    incluiNovaAresta(G, ordemG, 22, 28, 140);
    incluiNovaAresta(G, ordemG, 23, 26, 100);
    incluiNovaAresta(G, ordemG, 23, 26, 100);
    incluiNovaAresta(G, ordemG, 23, 26, 100);
    incluiNovaAresta(G, ordemG, 24, 25, 35);
    incluiNovaAresta(G, ordemG, 24, 27, 80);
    incluiNovaAresta(G, ordemG, 25, 31, 130);
    incluiNovaAresta(G, ordemG, 26, 29, 80);
    incluiNovaAresta(G, ordemG, 27, 31, 150);
    incluiNovaAresta(G, ordemG, 28, 29, 190);
    incluiNovaAresta(G, ordemG, 28, 33, 100);
    incluiNovaAresta(G, ordemG, 29, 36, 170);
    incluiNovaAresta(G, ordemG, 30, 37, 190);
    incluiNovaAresta(G, ordemG, 31, 30, 130);
    incluiNovaAresta(G, ordemG, 31, 32, 160);
    incluiNovaAresta(G, ordemG, 33, 34, 35);
    incluiNovaAresta(G, ordemG, 34, 35, 120);
    incluiNovaAresta(G, ordemG, 34, 39, 80);
    incluiNovaAresta(G, ordemG, 35, 36, 100);
    incluiNovaAresta(G, ordemG, 35, 36, 190);
    incluiNovaAresta(G, ordemG, 36, 37, 180);
    incluiNovaAresta(G, ordemG, 37, 39, 450);
    incluiNovaAresta(G, ordemG, 38, 39, 280);

    // Exibe os vértices disponíveis e as conexões entre eles.
    listaLocais(G, ordemG);
    imprimeGrafo(G, ordemG);

    // Coleta as entradas do usuário: vértices de origem e destino e a opção de exibir detalhes.
    printf("\nEscolha o local de origem (formato vN): ");
    scanf("%s", &origemStr);
    origem = converteVertice(origemStr);
    printf("\nEscolha o local de destino (formato vN): ");
    scanf("%s", &destinoStr);
    destino = converteVertice(destinoStr);
    printf("\nDeseja exibir os detalhes da arvore gerada pelo A*? (1-Sim, 0-Nao): ");
    scanf("%d", &escolha);
    exibirDetalhes = (escolha == 1);

    // Executa o algoritmo A* para encontrar o caminho mais curto.
    algoritmoAEstrela(G, ordemG, origem, destino, exibirDetalhes);

    // Libera a memória alocada para o grafo.
    destroiGrafo(&G, ordemG);

    return 0;
}
