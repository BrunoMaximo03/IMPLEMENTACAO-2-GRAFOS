#include <stdio.h>
#include <stdlib.h>

/* Adaptação do código DepthFirstPaths.java
   https://algs4.cs.princeton.edu/41graph/DepthFirstPaths.java.html
   Feito em C
   Ordem lexicográfica
   Classificação somente das arestas do vértice escolhido.
*/

typedef struct {
    int *vizinhos;
    int quantidade;
    int capacidade;
} ListaAdjacencia;

typedef struct {
    int vertice;
    int proximaAresta;
} QuadroDFS;

// Lista de adjacência dinâmica
ListaAdjacencia *listaAdj;
int *grau;
int n, m;

// Controle da Busca em profundidade
int *visited;
int *inStack;
int *tin, *tout;
int tempo = 0;

// Função para ordenar (ordem lexicográfica)
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void adicionarVizinho(ListaAdjacencia *lista, int vizinho) {
    if (lista->quantidade == lista->capacidade) {
        int novaCapacidade = (lista->capacidade == 0) ? 4 : (lista->capacidade * 2);
        int *novosVizinhos = realloc(lista->vizinhos, (size_t)novaCapacidade * sizeof(int));
        if (novosVizinhos == NULL) {
            printf("Erro de memoria ao expandir lista de adjacencia.\n");
            exit(1);
        }
        lista->vizinhos = novosVizinhos;
        lista->capacidade = novaCapacidade;
    }
    lista->vizinhos[lista->quantidade++] = vizinho;
}

// DFS iterativa para evitar estouro de pilha em grafos grandes
void dfs(int verticeInicial) {
    QuadroDFS *pilha = malloc((size_t)(n + 1) * sizeof(QuadroDFS));
    int top = -1;

    if (pilha == NULL) {
        printf("Erro de memoria ao criar pilha da DFS.\n");
        exit(1);
    }

    pilha[++top] = (QuadroDFS){verticeInicial, 0};
    visited[verticeInicial] = 1;
    inStack[verticeInicial] = 1;
    tin[verticeInicial] = ++tempo;

    while (top >= 0) {
        QuadroDFS *quadroAtual = &pilha[top];
        int verticeAtual = quadroAtual->vertice;

        if (quadroAtual->proximaAresta < grau[verticeAtual]) {
            int verticeVizinho = listaAdj[verticeAtual].vizinhos[quadroAtual->proximaAresta++];
            if (!visited[verticeVizinho]) {
                printf("Aresta de arvore: %d -> %d\n", verticeAtual, verticeVizinho);
                visited[verticeVizinho] = 1;
                inStack[verticeVizinho] = 1;
                tin[verticeVizinho] = ++tempo;
                pilha[++top] = (QuadroDFS){verticeVizinho, 0};
            }
        } else {
            inStack[verticeAtual] = 0;
            tout[verticeAtual] = ++tempo;
            top--;
        }
    }

    free(pilha);
}

// Classificação de arestas
void classificarAresta(int verticeOrigem, int verticeDestino) {
    if (tin[verticeDestino] == 0) {
        printf("%d -> %d : nao alcancado\n", verticeOrigem, verticeDestino);
    }
    else if (tin[verticeDestino] > tin[verticeOrigem] && tout[verticeDestino] < tout[verticeOrigem]) {
        printf("%d -> %d : avanco (forward)\n", verticeOrigem, verticeDestino);
    }
    else if (inStack[verticeDestino]) {
        printf("%d -> %d : retorno (back)\n", verticeOrigem, verticeDestino);
    }
    else if (tin[verticeDestino] < tin[verticeOrigem] && tout[verticeDestino] > tout[verticeOrigem]) {
        printf("%d -> %d : retorno (back)\n", verticeOrigem, verticeDestino);
    }
    else {
        printf("%d -> %d : cruzada (cross)\n", verticeOrigem, verticeDestino);
    }
}

int main(int argc, char *argv[]) {
    char nomeArquivo[512];
    int verticeInicial;

    // Entrada do arquivo: via argumento de linha de comando ou prompt
    if (argc > 1) {
        snprintf(nomeArquivo, sizeof(nomeArquivo), "%s", argv[1]);
    } else {
        printf("Digite o nome (ou caminho) do arquivo: ");
        if (scanf("%511s", nomeArquivo) != 1) {
            printf("Nome de arquivo invalido.\n");
            return 1;
        }
    }

    FILE *file = fopen(nomeArquivo, "r");
    if (file == NULL) {
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    if (fscanf(file, "%d %d", &n, &m) != 2) {
        printf("Formato invalido no cabecalho do arquivo.\n");
        fclose(file);
        return 1;
    }

    listaAdj = calloc((size_t)(n + 1), sizeof(ListaAdjacencia));
    grau = calloc((size_t)(n + 1), sizeof(int));
    visited = calloc((size_t)(n + 1), sizeof(int));
    inStack = calloc((size_t)(n + 1), sizeof(int));
    tin = calloc((size_t)(n + 1), sizeof(int));
    tout = calloc((size_t)(n + 1), sizeof(int));

    if (listaAdj == NULL || grau == NULL || visited == NULL || inStack == NULL || tin == NULL || tout == NULL) {
        printf("Erro de memoria ao inicializar estruturas do grafo.\n");
        fclose(file);
        return 1;
    }

    // Leitura das arestas
    for (int i = 0; i < m; i++) {
        int verticeOrigem, verticeDestino;
        if (fscanf(file, "%d %d", &verticeOrigem, &verticeDestino) != 2) {
            printf("Erro ao ler aresta na linha %d.\n", i + 2);
            fclose(file);
            return 1;
        }

        if (verticeOrigem < 1 || verticeOrigem > n || verticeDestino < 1 || verticeDestino > n) {
            printf("Aresta invalida encontrada: %d -> %d\n", verticeOrigem, verticeDestino);
            fclose(file);
            return 1;
        }

        adicionarVizinho(&listaAdj[verticeOrigem], verticeDestino);
        grau[verticeOrigem]++;
    }

    fclose(file);

    // Ordenar adjacências (ordem lexicográfica)
    for (int i = 1; i <= n; i++) {
        qsort(listaAdj[i].vizinhos, grau[i], sizeof(int), compare);
    }

    // Vértice escolhido
    printf("Digite o vertice desejado: ");
    scanf("%d", &verticeInicial);

    // DFS a partir do vértice
    printf("\n--- Busca em Profundidade ---\n");
    dfs(verticeInicial);

    // Classificação das arestas que saem do vértice inicial
    printf("\n--- Classificacao das arestas que saem de %d ---\n", verticeInicial);
    for (int i = 0; i < grau[verticeInicial]; i++) {
        int verticeDestino = listaAdj[verticeInicial].vizinhos[i];
        classificarAresta(verticeInicial, verticeDestino);
    }

    for (int i = 1; i <= n; i++) {
        free(listaAdj[i].vizinhos);
    }
    free(listaAdj);
    free(grau);
    free(visited);
    free(inStack);
    free(tin);
    free(tout);

    return 0;
}