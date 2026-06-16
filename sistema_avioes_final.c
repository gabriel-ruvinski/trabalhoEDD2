// ALUNO: GABRIEL HENRIQUE RUVINSKI

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// ========================================================================================
// FILAS

// Estrutura de dados do aviao
typedef struct Nodo_Fila {
    char identificador[7];   // ex: LA1234
    char nome[50];           // ex: LATAM Airlines
    char origem[50];         // ex: Curitiba
    char destino[50];        // ex: Sao Paulo
    struct Nodo_Fila *prox;
} *NODOPTR;

// Estrutura das filas
typedef struct {
    NODOPTR inicio;
    NODOPTR fim;
    int cont;
} Fila;

// Declaracoes globais
Fila filaDec = {NULL, NULL, 0};
Fila filaPou = {NULL, NULL, 0};
int pX, pY = 0;
int nLinhaDec, nLinhaPou = 0;

// ========================================================================================
// FUNCOES DA FILA

NODOPTR criaNodo() {
    NODOPTR p;
    p = (NODOPTR) malloc(sizeof(struct Nodo_Fila));
    if (!p) {
        printf("Erro de alocacao!");
        return NULL;
    }
    return p;
}

void insereFila(char identificador[7], char nome[50], char origem[50], char destino[50], Fila *fila) {
    NODOPTR nodo = criaNodo();
    strcpy(nodo->identificador, identificador);
    strcpy(nodo->nome, nome);
    strcpy(nodo->origem, origem);
    strcpy(nodo->destino, destino);
    nodo->prox = NULL;
    if (fila->fim == NULL)
        fila->inicio = nodo;
    else
        fila->fim->prox = nodo;
    fila->fim = nodo;
    fila->cont++;
}

NODOPTR removeFila(Fila *fila) {
    NODOPTR nodo = fila->inicio;
    fila->inicio = nodo->prox;
    if (fila->inicio == NULL)
        fila->fim = NULL;
    fila->cont--;
    return nodo; // chamador e responsavel por liberar
}

// ========================================================================================
// UTILITARIOS

void leString(char *dest, int tam) {
    fgets(dest, tam, stdin);
    int len = strlen(dest);
    if (dest[len-1] == '\n')
        dest[len-1] = '\0';
    else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

void gotoxy(int x, int y) {
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void pausar() {
    printf("\nPressione Enter para continuar...");
    getchar();
}

// ========================================================================================
// CABECALHO / TELA PRINCIPAL

void titulo(char *texto) {
    printf("%c%c%c%c%c %s %c%c%c%c%c",
           201, 205, 205, 205, 205,
           texto,
           205, 205, 205, 205, 187);
}

void tampa(int posX, int posY) {
    gotoxy(posX, ++posY);
    printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
        200,
        205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,205,
        188);
}

void cabecalho() {
    NODOPTR aux;
    int i;
    gotoxy(0, 0);

    // MENU
    printf("===== MENU =====");
    printf("%30s", "");

    // DECOLAGEM
    pX = 46;
    pY = 0;
    nLinhaDec = 2;
    aux = filaDec.inicio;
    titulo("FILA DECOLAGEM");

    for (i = 0; i < filaDec.cont && i < 9; i++) {
        gotoxy(pX, ++pY);
        printf("%c %d%c. %-18s %c", 186, i+1, 248, aux->identificador, 186);
        aux = aux->prox;
        nLinhaDec++;
    }

    if (filaDec.cont == 0) {
        gotoxy(pX, ++pY);
        printf("%c -%21c %c", 186, ' ', 186);
    }
    if (filaDec.cont > 9) {
        nLinhaDec += 2;
        gotoxy(pX, ++pY);
        printf("%c ... %18c %c", 186, ' ', 186);
    }

    tampa(pX, pY);

    // POUSO
    pX += 30;
    pY = 0;
    nLinhaPou = 2;
    aux = filaPou.inicio;
    gotoxy(pX, pY);
    titulo("  FILA POUSO  ");

    for (i = 0; i < filaPou.cont && i < 9; i++) {
        gotoxy(pX, ++pY);
        printf("%c %d%c. %-18s %c", 186, i+1, 248, aux->identificador, 186);
        aux = aux->prox;
        nLinhaPou++;
    }

    if (filaPou.cont == 0) {
        gotoxy(pX, ++pY);
        printf("%c -%21c %c", 186, ' ', 186);
    }
    if (filaPou.cont > 9) {
        nLinhaPou += 2;
        gotoxy(pX, ++pY);
        printf("%c ... %18c %c", 186, ' ', 186);
    }

    tampa(pX, pY);

    gotoxy(0, 2);
}

// ========================================================================================
// VISUALIZACAO COMPLETA DAS FILAS

void filasCompletas() {
    NODOPTR aux;
    int i;
    system("cls");

    printf("=== FILA DE DECOLAGEM (%d) ===\n", filaDec.cont);
    if (filaDec.cont == 0) {
        printf("  Fila vazia!\n");
    } else {
        aux = filaDec.inicio;
        for (i = 0; i < filaDec.cont; i++) {
            printf("  %d%c. %s\n", i+1, 248, aux->identificador);
            aux = aux->prox;
        }
    }

    printf("\n=== FILA DE POUSO (%d) ===\n", filaPou.cont);
    if (filaPou.cont == 0) {
        printf("  Fila vazia!\n");
    } else {
        aux = filaPou.inicio;
        for (i = 0; i < filaPou.cont; i++) {
            printf("  %d%c. %s\n", i+1, 248, aux->identificador);
            aux = aux->prox;
        }
    }

    pausar();
    system("cls");
}

// ========================================================================================
// DECOLAGEM

void adicionarDecolagem() {
    char identificador[7], nome[50], origem[50], destino[50];
    system("cls");

    printf("=== ADICIONAR VOO - DECOLAGEM ===\n\n");

    printf("Identificador do voo (ex: LA1234): ");
    leString(identificador, 7);

    printf("Nome da companhia: ");
    leString(nome, 50);

    printf("Origem: ");
    leString(origem, 50);

    printf("Destino: ");
    leString(destino, 50);

    insereFila(identificador, nome, origem, destino, &filaDec);

    printf("\n-> Voo %s adicionado a fila de decolagem!", identificador);

    Sleep(1500);
    system("cls");
}

void autorizarDecolagem() {
    NODOPTR nodo;
    system("cls");

    if (!filaDec.inicio) {
        printf("=== AUTORIZAR DECOLAGEM ===\n\n");
        printf("-> Fila de decolagem vazia!");
        pausar();
        system("cls");
        return;
    }

    nodo = filaDec.inicio;

    printf("=== AUTORIZAR DECOLAGEM ===\n\n");
    printf("Proximo voo na fila:\n");
    printf("  Identificador : %s\n", nodo->identificador);
    printf("  Companhia     : %s\n", nodo->nome);
    printf("  Origem        : %s\n", nodo->origem);
    printf("  Destino       : %s\n", nodo->destino);
    printf("\nConfirmar decolagem? (1=Sim / 0=Nao): ");

    char op[3];
    leString(op, 3);

    if (op[0] == '1') {
        nodo = removeFila(&filaDec);
        printf("\n-> Voo %s autorizado para decolagem. Bom voo!", nodo->identificador);
        free(nodo);
    } else {
        printf("\n-> Decolagem cancelada.");
    }

    Sleep(1500);
    system("cls");
}

// ========================================================================================
// POUSO

void adicionarPouso() {
    char identificador[7], nome[50], origem[50], destino[50];
    system("cls");

    printf("=== ADICIONAR VOO - POUSO ===\n\n");

    printf("Identificador do voo (ex: G31122): ");
    leString(identificador, 7);

    printf("Nome da companhia: ");
    leString(nome, 50);

    printf("Origem: ");
    leString(origem, 50);

    printf("Destino: ");
    leString(destino, 50);

    insereFila(identificador, nome, origem, destino, &filaPou);

    printf("\n-> Voo %s adicionado a fila de pouso!", identificador);

    Sleep(1500);
    system("cls");
}

void autorizarPouso() {
    NODOPTR nodo;
    system("cls");

    if (!filaPou.inicio) {
        printf("=== AUTORIZAR POUSO ===\n\n");
        printf("-> Fila de pouso vazia!");
        pausar();
        system("cls");
        return;
    }

    nodo = filaPou.inicio;

    printf("=== AUTORIZAR POUSO ===\n\n");
    printf("Proximo voo na fila:\n");
    printf("  Identificador : %s\n", nodo->identificador);
    printf("  Companhia     : %s\n", nodo->nome);
    printf("  Origem        : %s\n", nodo->origem);
    printf("  Destino       : %s\n", nodo->destino);
    printf("\nConfirmar pouso? (1=Sim / 0=Nao): ");

    char op[3];
    leString(op, 3);

    if (op[0] == '1') {
        nodo = removeFila(&filaPou);
        printf("\n-> Voo %s autorizado para pousar. Bem-vindo!", nodo->identificador);
        free(nodo);
    } else {
        printf("\n-> Pouso cancelado.");
    }

    Sleep(1500);
    system("cls");
}

// ========================================================================================
// MENU PRINCIPAL

void menuPrincipal() {
    char opStr[3];
    int op;
    do {
        cabecalho();
        printf("1. Autorizar decolagem\n");
        printf("2. Autorizar pouso\n");
        printf("3. Adicionar aviao na fila de decolagem\n");
        printf("4. Adicionar aviao na fila de pouso\n");
        printf("5. Exibir as filas completas\n");
        printf("0. Sair\n");
        printf("O que deseja fazer?\n");
        printf("-> ");
        leString(opStr, 3);
        op = atoi(opStr);

        switch (op) {
            case 1: autorizarDecolagem(); break;
            case 2: autorizarPouso();     break;
            case 3: adicionarDecolagem(); break;
            case 4: adicionarPouso();     break;
            case 5: filasCompletas();     break;
            case 0: break;
            default:
                system("cls");
                gotoxy(0, 9);
                printf("Opcao invalida!");
                Sleep(800);
                system("cls");
        }
    } while (op != 0);
}

// ========================================================================================
// MAIN

int main() {
    system("cls");
    menuPrincipal();
    return 0;
}