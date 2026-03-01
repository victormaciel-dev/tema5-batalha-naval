#include <stdio.h>

#define N 10

// Representações no tabuleiro
#define AGUA '.'
#define NAVIO 'N'

// Representações na camada de efeito
#define VAZIO ' '
#define EFEITO 'X'
#define ACERTO '*'

void limparEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int dentro(int l, int c) {
    return (l >= 0 && l < N && c >= 0 && c < N);
}

void initBoard(char b[N][N], char fill) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            b[i][j] = fill;
        }
    }
}

void printBoard(char board[N][N], char overlay[N][N], int mostrarNavios) {
    printf("\n    ");
    for (int c = 0; c < N; c++) printf("%2d ", c);
    printf("\n");

    for (int i = 0; i < N; i++) {
        printf("%2d |", i);
        for (int j = 0; j < N; j++) {
            char out = AGUA;

            // base: agua ou navio (se permitido mostrar)
            if (mostrarNavios && board[i][j] == NAVIO) out = NAVIO;

            // overlay: prioridade (efeito / acerto)
            if (overlay[i][j] == EFEITO) out = EFEITO;
            if (overlay[i][j] == ACERTO) out = ACERTO;

            printf(" %c ", out);
        }
        printf("|\n");
    }

    printf("\nLegenda:\n");
    printf("  %c = Agua\n", AGUA);
    printf("  %c = Navio (quando exibido)\n", NAVIO);
    printf("  %c = Area de efeito\n", EFEITO);
    printf("  %c = Acerto (navio dentro da area)\n", ACERTO);
}

int podePosicionarLinha(char board[N][N], int l, int c, int tam, int dl, int dc) {
    for (int k = 0; k < tam; k++) {
        int nl = l + k * dl;
        int nc = c + k * dc;
        if (!dentro(nl, nc)) return 0;
        if (board[nl][nc] == NAVIO) return 0;
    }
    return 1;
}

void posicionarLinha(char board[N][N], int l, int c, int tam, int dl, int dc) {
    for (int k = 0; k < tam; k++) {
        int nl = l + k * dl;
        int nc = c + k * dc;
        board[nl][nc] = NAVIO;
    }
}

// Módulo Novato: usa vetores (linha ou coluna)
// Aqui a gente faz via função genérica, mas o conceito é o mesmo: acessar sequência.
void colocarNavioNovato(char board[N][N]) {
    // Exemplo: um navio horizontal de tamanho 4 na linha 2, col 1
    if (podePosicionarLinha(board, 2, 1, 4, 0, 1))
        posicionarLinha(board, 2, 1, 4, 0, 1);

    // Exemplo: um navio vertical de tamanho 3 na linha 5, col 7
    if (podePosicionarLinha(board, 5, 7, 3, 1, 0))
        posicionarLinha(board, 5, 7, 3, 1, 0);
}

// Módulo Aventureiro: matrizes + loops aninhados + diagonal
void colocarNaviosAventureiro(char board[N][N]) {
    // Navio diagonal principal (descendo pra direita) tamanho 4
    if (podePosicionarLinha(board, 0, 0, 4, 1, 1))
        posicionarLinha(board, 0, 0, 4, 1, 1);

    // Navio diagonal secundária (descendo pra esquerda) tamanho 3
    if (podePosicionarLinha(board, 1, 9, 3, 1, -1))
        posicionarLinha(board, 1, 9, 3, 1, -1);

    // Mais um horizontal tamanho 5
    if (podePosicionarLinha(board, 8, 2, 5, 0, 1))
        posicionarLinha(board, 8, 2, 5, 0, 1);
}

// Camada de efeito: marca o overlay e marca ACERTO se tiver navio
void marcarCelula(char board[N][N], char overlay[N][N], int l, int c) {
    if (!dentro(l, c)) return;

    if (board[l][c] == NAVIO) overlay[l][c] = ACERTO;
    else overlay[l][c] = EFEITO;
}

// Habilidade: CRUZ (raio r) -> mesma linha e coluna
void habilidadeCruz(char board[N][N], char overlay[N][N], int centroL, int centroC, int r) {
    for (int i = -r; i <= r; i++) {
        // vertical
        marcarCelula(board, overlay, centroL + i, centroC);
        // horizontal
        marcarCelula(board, overlay, centroL, centroC + i);
    }
}

// Habilidade: CONE para cima (altura h)
// No cone, quanto mais perto do topo (mais longe do centro), mais “aberto”.
void habilidadeConeCima(char board[N][N], char overlay[N][N], int centroL, int centroC, int h) {
    for (int dist = 0; dist <= h; dist++) {
        int l = centroL - dist;
        int abertura = dist; // abre 0,1,2,3...
        for (int dc = -abertura; dc <= abertura; dc++) {
            int c = centroC + dc;
            marcarCelula(board, overlay, l, c);
        }
    }
}

// Habilidade: OCTAEDRO (losango) -> distância Manhattan <= r
void habilidadeOctaedro(char board[N][N], char overlay[N][N], int centroL, int centroC, int r) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int dist = (i - centroL);
            if (dist < 0) dist = -dist;
            int dist2 = (j - centroC);
            if (dist2 < 0) dist2 = -dist2;

            // Condicional dentro do loop: define a forma do losango
            if (dist + dist2 <= r) {
                marcarCelula(board, overlay, i, j);
            }
        }
    }
}

int lerInt(const char *msg, int min, int max) {
    int x;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &x) != 1) {
            printf("Entrada invalida. Tente de novo.\n");
            limparEntrada();
            continue;
        }
        if (x < min || x > max) {
            printf("Valor fora do intervalo (%d a %d). Tente de novo.\n", min, max);
            continue;
        }
        return x;
    }
}

int main() {
    char board[N][N];
    char overlay[N][N];

    initBoard(board, AGUA);
    initBoard(overlay, VAZIO);

    // Montagem do tabuleiro por módulos (novato + aventureiro)
    colocarNavioNovato(board);
    colocarNaviosAventureiro(board);

    int opcao;
    int mostrarNavios = 1;

    do {
        printf("\n=============================\n");
        printf(" TEMA 5 - BATALHA NAVAL (C)\n");
        printf("=============================\n");
        printf("1 - Mostrar tabuleiro\n");
        printf("2 - Alternar mostrar navios (atual: %s)\n", mostrarNavios ? "SIM" : "NAO");
        printf("3 - Aplicar habilidade: CRUZ\n");
        printf("4 - Aplicar habilidade: CONE (para cima)\n");
        printf("5 - Aplicar habilidade: OCTAEDRO (losango)\n");
        printf("6 - Limpar area de efeito\n");
        printf("0 - Sair\n");

        opcao = lerInt("Escolha: ", 0, 6);

        if (opcao == 1) {
            printBoard(board, overlay, mostrarNavios);

        } else if (opcao == 2) {
            mostrarNavios = !mostrarNavios;
            printf("Mostrar navios agora: %s\n", mostrarNavios ? "SIM" : "NAO");

        } else if (opcao == 3) {
            int l = lerInt("Centro (linha 0-9): ", 0, 9);
            int c = lerInt("Centro (coluna 0-9): ", 0, 9);
            int r = lerInt("Raio (1-4): ", 1, 4);

            initBoard(overlay, VAZIO);
            habilidadeCruz(board, overlay, l, c, r);
            printBoard(board, overlay, mostrarNavios);

        } else if (opcao == 4) {
            int l = lerInt("Centro (linha 0-9): ", 0, 9);
            int c = lerInt("Centro (coluna 0-9): ", 0, 9);
            int h = lerInt("Altura do cone (1-4): ", 1, 4);

            initBoard(overlay, VAZIO);
            habilidadeConeCima(board, overlay, l, c, h);
            printBoard(board, overlay, mostrarNavios);

        } else if (opcao == 5) {
            int l = lerInt("Centro (linha 0-9): ", 0, 9);
            int c = lerInt("Centro (coluna 0-9): ", 0, 9);
            int r = lerInt("Raio do losango (1-4): ", 1, 4);

            initBoard(overlay, VAZIO);
            habilidadeOctaedro(board, overlay, l, c, r);
            printBoard(board, overlay, mostrarNavios);

        } else if (opcao == 6) {
            initBoard(overlay, VAZIO);
            printf("Area de efeito limpa.\n");
        }

    } while (opcao != 0);

    printf("Encerrando...\n");
    return 0;
}
