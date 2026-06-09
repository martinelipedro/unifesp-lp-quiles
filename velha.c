#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ==========================================
// PROTÓTIPOS DAS FUNÇÕES
// ==========================================

void inicializarTabuleiro(char tabuleiro[3][3]);
void exibirTabuleiro(char tabuleiro[3][3]);
int validarJogada(char tabuleiro[3][3], int linha, int coluna);
char verificarVencedor(char tabuleiro[3][3]);
int verificarEmpate(char tabuleiro[3][3]);
void jogadaComputadorBasica(char tabuleiro[3][3], char pecaComp);
void jogadaComputadorIntermediaria(char tabuleiro[3][3], char pecaComp, char pecaJogador);
int menuInicial();
int menuDificuldade();

int main() {
    char tabuleiro[3][3];
    int modoJogo, dificuldade = 1;
    char jogadorAtual = 'X'; // Jogador humano sempre x
    int jogoAtivo = 1;

    srand(time(NULL));

    printf("=== BEM-VINDO AO JOGO DA VELHA ===\n");
    modoJogo = menuInicial();

    if (modoJogo == 2) dificuldade = menuDificuldade();


    inicializarTabuleiro(tabuleiro);

    while (jogoAtivo) {
        exibirTabuleiro(tabuleiro);

        if (jogadorAtual == 'X' || (jogadorAtual == 'O' && modoJogo == 1)) {
            int linha, coluna;
            int jogadaValida = 0;

            while (!jogadaValida) {
                printf("\nJogador %c, digite a linha (0-2) e coluna (0-2) separadas por espaco: ", jogadorAtual);

                if (scanf("%d %d", &linha, &coluna) != 2) {
                    printf("Erro: Digite apenas numeros inteiros de 0 a 2!\n");
                    while (getchar() != '\n'); // Limpa buffer
                    continue;
                }

                if (validarJogada(tabuleiro, linha, coluna)) {
                    tabuleiro[linha][coluna] = jogadorAtual;
                    jogadaValida = 1;
                } else printf("Jogada invalida! Tente novamente.\n");
            }
        }
        else if (jogadorAtual == 'O' && modoJogo == 2) {
            printf("\nTurno do Computador...\n");
            if (dificuldade == 1) jogadaComputadorBasica(tabuleiro, 'O');
            else jogadaComputadorIntermediaria(tabuleiro, 'O', 'X');
        }

        char vencedor = verificarVencedor(tabuleiro);
        if (vencedor != ' ') {
            exibirTabuleiro(tabuleiro);
            printf("\n--- FIM DE JOGO ---\n");
            printf("O Vencedor foi o jogador: %c!\n", vencedor);
            jogoAtivo = 0;
        } else if (verificarEmpate(tabuleiro)) {
            exibirTabuleiro(tabuleiro);
            printf("\n--- FIM DE JOGO ---\n");
            printf("Deu Velha! O tabuleiro esta cheio.\n");
            jogoAtivo = 0;
        } else {
            jogadorAtual = (jogadorAtual == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}

void inicializarTabuleiro(char tabuleiro[3][3]) {
    int i, j;

    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            tabuleiro[i][j] = ' ';
        }
    }
}

void exibirTabuleiro(char tabuleiro[3][3]) {
    int i;
    printf("\n  0   1   2\n");
    for(i = 0; i < 3; i++) {
        printf("%d %c | %c | %c \n", i, tabuleiro[i][0], tabuleiro[i][1], tabuleiro[i][2]);
        if(i < 2) printf(" ---+---+---\n");
    }
    printf("\n");
}

int validarJogada(char tabuleiro[3][3], int linha, int coluna) {

    if(linha < 0 || linha > 2) {
        return 0;
    }

    if(coluna < 0 || coluna > 2) {
        return 0;
    }

    if(tabuleiro[linha][coluna] != ' ') {
        return 0;
    }

    return 1;
}

char verificarVencedor(char tabuleiro[3][3]) {

    int i;

    // Linhas
    for(i = 0; i < 3; i++) {
        if(tabuleiro[i][0] == tabuleiro[i][1] &&
           tabuleiro[i][1] == tabuleiro[i][2] &&
           tabuleiro[i][0] != ' ') {

            return tabuleiro[i][0];
        }
    }

    // Colunas
    for(i = 0; i < 3; i++) {
        if(tabuleiro[0][i] == tabuleiro[1][i] &&
           tabuleiro[1][i] == tabuleiro[2][i] &&
           tabuleiro[0][i] != ' ') {

            return tabuleiro[0][i];
        }
    }

    // Diagonal principal
    if(tabuleiro[0][0] == tabuleiro[1][1] &&
       tabuleiro[1][1] == tabuleiro[2][2] &&
       tabuleiro[0][0] != ' ') {

        return tabuleiro[0][0];
    }

    // Diagonal secundária
    if(tabuleiro[0][2] == tabuleiro[1][1] &&
       tabuleiro[1][1] == tabuleiro[2][0] &&
       tabuleiro[0][2] != ' ') {

        return tabuleiro[0][2];
    }

    return ' ';
}

int verificarEmpate(char tabuleiro[3][3]) {

    int i, j;

    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {

            if(tabuleiro[i][j] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}

int menuInicial() {
    int opcao;

    do {
        printf("\n1 - Jogador vs Jogador\n");
        printf("2 - Jogador vs Computador\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida! Digite um numero.\n");
            while (getchar() != '\n'); // Limpa buffer
            opcao = -1;
            continue;
        }

        if (opcao < 1 || opcao > 2) {
            printf("Opcao inexistente! Escolha 1 ou 2.\n");
        }
    } while (opcao < 1 || opcao > 2);

    return opcao;
}

int menuDificuldade() {
    int opcao;

    do {
        printf("\nEscolha a Dificuldade do Computador:\n");
        printf("1 - Basica\n");
        printf("2 - Intermediaria\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida! Digite um numero.\n");
            while (getchar() != '\n'); // Limpa buffer
            opcao = -1;
            continue;
        }

        if (opcao < 1 || opcao > 2) {
            printf("Opcao inexistente! Escolha 1 ou 2.\n");
        }
    } while (opcao < 1 || opcao > 2);

    return opcao;
}

void jogadaComputadorBasica(char tabuleiro[3][3], char pecaComp) {
    int linha, coluna;
    int jogadaValida = 0;

    while (!jogadaValida) {
        linha = rand() % 3;
        coluna = rand() % 3;

        if (tabuleiro[linha][coluna] == ' ') {
            tabuleiro[linha][coluna] = pecaComp;
            jogadaValida = 1;
        }
    }
}

void jogadaComputadorIntermediaria(char tabuleiro[3][3], char pecaComp, char pecaJogador) {
    int i, j;
    int contJogador, contVazio;
    int linhaBloqueio = -1, colunaBloqueio = -1;

    // 1. Linhas
    for (i = 0; i < 3; i++) {
        contJogador = 0;
        contVazio = 0;
        int colEspaco = -1;
        for (j = 0; j < 3; j++) {
            if (tabuleiro[i][j] == pecaJogador) contJogador++;
            else if (tabuleiro[i][j] == ' ') {
                contVazio++;
                colEspaco = j;
            }
        }
        if (contJogador == 2 && contVazio == 1) {
            linhaBloqueio = i;
            colunaBloqueio = colEspaco;
            break;
        }
    }

    // 2. Colunas
    if (linhaBloqueio == -1) {
        for (j = 0; j < 3; j++) {
            contJogador = 0;
            contVazio = 0;
            int linEspaco = -1;
            for (i = 0; i < 3; i++) {
                if (tabuleiro[i][j] == pecaJogador) contJogador++;
                else if (tabuleiro[i][j] == ' ') {
                    contVazio++;
                    linEspaco = i;
                }
            }
            if (contJogador == 2 && contVazio == 1) {
                linhaBloqueio = linEspaco;
                colunaBloqueio = j;
                break;
            }
        }
    }

    // 3. Diagonal Principal
    if (linhaBloqueio == -1) {
        contJogador = 0;
        contVazio = 0;
        int indEspaco = -1;
        for (i = 0; i < 3; i++) {
            if (tabuleiro[i][i] == pecaJogador) contJogador++;
            else if (tabuleiro[i][i] == ' ') {
                contVazio++;
                indEspaco = i;
            }
        }
        if (contJogador == 2 && contVazio == 1) {
            linhaBloqueio = indEspaco;
            colunaBloqueio = indEspaco;
        }
    }

    if (linhaBloqueio == -1) {
        contJogador = 0;
        contVazio = 0;
        int linEspaco = -1, colEspaco = -1;
        for (i = 0; i < 3; i++) {
            if (tabuleiro[i][2 - i] == pecaJogador) contJogador++;
            else if (tabuleiro[i][2 - i] == ' ') {
                contVazio++;
                linEspaco = i;
                colEspaco = 2 - i;
            }
        }
        if (contJogador == 2 && contVazio == 1) {
            linhaBloqueio = linEspaco;
            colunaBloqueio = colEspaco;
        }
    }

    if (linhaBloqueio != -1 && colunaBloqueio != -1) tabuleiro[linhaBloqueio][colunaBloqueio] = pecaComp;
    else jogadaComputadorBasica(tabuleiro, pecaComp);
}
