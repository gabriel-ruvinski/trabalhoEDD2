// ALUNO: GABRIEL HENRIQUE RUVINSKI

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define TAM      31   // tamanho do labirinto
#define OFFSET_X 22   // coluna onde o labirinto comeca
#define OFFSET_Y 2    // linha onde o labirinto comeca
#define DELAY_MS 30   // velocidade da animacao (ms)

// ========================================================================================
// STRUCTS

typedef struct {
    bool parede;
    bool visitada;
    bool beco;
} Posicao;

Posicao labirinto[TAM][TAM];

// No da pilha encadeada
typedef struct No {
    int valor;       // coordenada codificada: i*100 + j
    struct No* prox;
} No;

// Pilha encadeada
typedef struct {
    No* topo;
    int tamanho;
} Pilha;

// ========================================================================================
// PILHA

void inicializarPilha(Pilha* p) {
    p->topo = NULL;
    p->tamanho = 0;
}

bool pilhaVazia(Pilha* p) {
    return p->topo == NULL;
}

void push(Pilha* p, int valor) {
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
}

int pop(Pilha* p) {
    if(pilhaVazia(p)) return -1;
    No* temp = p->topo;
    int valor = temp->valor;
    p->topo = temp->prox;
    free(temp);
    p->tamanho--;
    return valor;
}

void liberarPilha(Pilha* p) {
    while(!pilhaVazia(p)) pop(p);
}

// ========================================================================================
// CONSOLE

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void esconderCursor() {
    CONSOLE_CURSOR_INFO ci = {1, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

// ========================================================================================
// GERACAO DO LABIRINTO

int configurarSeed() {
    unsigned int seed;
    printf("Deseja inserir uma semente? (0 para aleatoria)\n");
    printf("-> ");
    scanf("%u", &seed);
    if(seed == 0)
        seed = time(NULL);
    srand(seed);
    return seed;
}

void inicializarLab() {
    int i, j;
    for(i = 0; i < TAM; i++) {
        for(j = 0; j < TAM; j++) {
            labirinto[i][j].parede   = true;
            labirinto[i][j].visitada = false;
            labirinto[i][j].beco     = false;
        }
    }
}

// Gera o labirinto recursivamente com DFS e embaralhamento Fisher-Yates
void dfs(int x, int y) {
    int dirs[4][2] = {
        {0, 2}, {0, -2}, {2, 0}, {-2, 0}
    };
    int i;

    labirinto[x][y].parede   = false;
    labirinto[x][y].visitada = true;

    for(i = 3; i > 0; i--) {
        int r = rand() % (i + 1);
        int tmp0 = dirs[r][0], tmp1 = dirs[r][1];
        dirs[r][0] = dirs[i][0]; dirs[r][1] = dirs[i][1];
        dirs[i][0] = tmp0;       dirs[i][1] = tmp1;
    }

    for(i = 0; i < 4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        if(nx > 0 && nx < TAM-1 && ny > 0 && ny < TAM-1) {
            if(!labirinto[nx][ny].visitada) {
                labirinto[x + dirs[i][0]/2][y + dirs[i][1]/2].parede = false;
                dfs(nx, ny);
            }
        }
    }
}

void gerarLab() {
    inicializarLab();
    dfs(1, 1);
    labirinto[1][1].parede         = false;
    labirinto[TAM-2][TAM-2].parede = false;
}

// ========================================================================================
// EXIBICAO

// Imprime uma unica celula na posicao correta do console
void imprimirCelula(int i, int j, bool rato) {
    gotoxy(OFFSET_X + j * 2, OFFSET_Y + i);

    if(rato) {
        printf("%c", 64);                  // rato representado por @
    } else if(i == 1 && j == 1) {
        printf("EE");                      // entrada
    } else if(i == TAM-2 && j == TAM-2) {
        printf("SS");                      // saida
    } else if(labirinto[i][j].parede) {
        printf("%c%c", 219, 219);          // bloco solido
    } else if(labirinto[i][j].beco) {
        printf("%c%c", 176, 176);          // bloco pontilhado
    } else if(labirinto[i][j].visitada) {
        printf(". ");                      // visitada
    } else {
        printf("  ");                      // livre
    }
}

// Imprime o labirinto completo
void imprimirLab() {
    int i, j;
    system("cls");
    esconderCursor();

    for(i = 0; i < TAM; i++)
        for(j = 0; j < TAM; j++)
            imprimirCelula(i, j, false);
}

// Atualiza o painel de informacoes na esquerda
void atualizarPainel(unsigned int seed, int movimentos, double tempo) {
    gotoxy(2, 2); printf("* Seed: %u", seed);
    gotoxy(2, 3); printf("* Tempo: %.1fs", tempo);
    gotoxy(2, 4); printf("* Movimentos: %d", movimentos);
}

// Imprime o cabecalho e legenda
void imprimirCabecalho() {
    gotoxy(0, 0);
    printf("---------- LABIRINTO ---------------------------------------------------------------");
    gotoxy(2, 6);  printf("Legenda:");
    gotoxy(2, 7);  printf("%c = rato", 64);
    gotoxy(2, 8);  printf(". = visitado");
    gotoxy(2, 9);  printf("%c%c = beco", 176, 176);
    gotoxy(2, 10); printf("%c%c = parede", 219, 219);
}

// ========================================================================================
// RESOLUCAO (BACKTRACKING)

void resolverLab(unsigned int seed) {
    Pilha p;
    inicializarPilha(&p);

    int i = 1, j = 1;
    int movimentos = 0;
    clock_t inicio = clock();

    int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};

    while(!(i == TAM-2 && j == TAM-2)) {

        labirinto[i][j].visitada = true;
        imprimirCelula(i, j, true);

        double tempo = (double)(clock() - inicio) / CLOCKS_PER_SEC;
        atualizarPainel(seed, movimentos, tempo);

        Sleep(DELAY_MS);

        imprimirCelula(i, j, false);

        // Procura vizinho livre nao visitado e nao beco
        int ni = -1, nj = -1, d;
        for(d = 0; d < 4; d++) {
            int ti = i + dirs[d][0];
            int tj = j + dirs[d][1];
            if(ti >= 0 && ti < TAM && tj >= 0 && tj < TAM) {
                if(!labirinto[ti][tj].parede   &&
                   !labirinto[ti][tj].visitada &&
                   !labirinto[ti][tj].beco) {
                    ni = ti;
                    nj = tj;
                    break;
                }
            }
        }

        if(ni != -1) {
            // Empilha posicao atual e avanca
            push(&p, i * 100 + j);
            i = ni;
            j = nj;
            movimentos++;
        } else {
            // Beco: marca e retrocede pela pilha
            labirinto[i][j].beco = true;
            imprimirCelula(i, j, false);

            if(pilhaVazia(&p)) {
                gotoxy(2, 12);
                printf("Sem saida!");
                liberarPilha(&p);
                return;
            }

            int val = pop(&p);
            i = val / 100;
            j = val % 100;
            movimentos++;
        }
    }

    // Saida encontrada
    double tempo = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    atualizarPainel(seed, movimentos, tempo);
    imprimirCelula(i, j, true);

    gotoxy(2, 12);
    printf("Saida encontrada!");

    liberarPilha(&p);
}

// ========================================================================================
// MAIN

int main() {
    unsigned int seed = configurarSeed();
    gerarLab();

    // Reseta flags de visitada usadas pelo DFS de geracao
    int i, j;
    for(i = 0; i < TAM; i++)
        for(j = 0; j < TAM; j++)
            labirinto[i][j].visitada = false;

    imprimirLab();
    imprimirCabecalho();
    atualizarPainel(seed, 0, 0.0);

    gotoxy(2, 33); printf("Pressione qualquer tecla");
    gotoxy(2, 34); printf("para resolver...");
    getch();

    gotoxy(2, 33); printf("                           ");
    gotoxy(2, 34); printf("                     ");

    resolverLab(seed);

    gotoxy(0, OFFSET_Y + TAM + 1);
    return 0;
}