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
    char jogadorAtual = 'X'; // Jogador Humano 1 sempre começa com X
    int jogoAtivo = 1;

    srand(time(NULL));

    printf("=== BEM-VINDO AO JOGO DA VELHA ===\n");
    modoJogo = menuInicial(); // 1 - PvP, 2 - PvC

    if (modoJogo == 2) {
        dificuldade = menuDificuldade(); // 1 - Básica, 2 - Intermediária
    }

    inicializarTabuleiro(tabuleiro);

    while (jogoAtivo) {
        exibirTabuleiro(tabuleiro);
        
        // Fluxo de jogada do Jogador 1 ('X') ou Jogador 2 em modo PvP
        if (jogadorAtual == 'X' || (jogadorAtual == 'O' && modoJogo == 1)) {
            int linha, coluna;
            int jogadaValida = 0;

            while (!jogadaValida) {
                printf("\nJogador %c, digite a linha (0-2) e coluna (0-2) separadas por espaco: ", jogadorAtual);
                scanf("%d %d", &linha, &coluna);

                if (validarJogada(tabuleiro, linha, coluna)) {
                    tabuleiro[linha][coluna] = jogadorAtual;
                    jogadaValida = 1;
                } else {
                    printf("Jogada invalida! Tente novamente.\n");
                }
            }
        } 
        // Fluxo de jogada do Computador ('O') em modo PvC
        else if (jogadorAtual == 'O' && modoJogo == 2) {
            printf("\nTurno do Computador...\n");
            if (dificuldade == 1) {
                jogadaComputadorBasica(tabuleiro, 'O');
            } else {
                jogadaComputadorIntermediaria(tabuleiro, 'O', 'X');
            }
        }

        // Verifica status do jogo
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
            // Alterna o jogador
            jogadorAtual = (jogadorAtual == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}






/ Responsável por preencher a matriz 3x3 com espaços em branco ' '
void inicializarTabuleiro(char tabuleiro[3][3]) {
    int i, j;

    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            tabuleiro[i][j] = ' ';
        }
    }
}

// Responsável por printar o tabuleiro formatado na tela
void exibirTabuleiro(char tabuleiro[3][3]) {
    // TODO: Implementar os prints com as linhas e colunas
}

// Verifica se a posição está dentro dos limites (0 a 2) e se está vazia (' ')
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

// Procura vencedor nas linhas, colunas e diagonais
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

// Verifica se todas as casas estão preenchidas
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

// Exibe as opções de modo de jogo e retorna a escolha do usuário
int menuInicial() {

    int opcao;

    printf("\n1 - Jogador vs Jogador\n");
    printf("2 - Jogador vs Computador\n");
    printf("Escolha: ");
    scanf("%d", &opcao);

    return opcao;
}

// Exibe as opções de IA e retorna a escolha do usuário
int menuDificuldade() {
    // TODO: Implementar print das dificuldades (1 para Básica, 2 para Intermediária)
    return 1;
}

// IA Nível Básico: Sorteia linha e coluna até achar uma posição vazia e joga
void jogadaComputadorBasica(char tabuleiro[3][3], char pecaComp) {
    // TODO: Usar rand() % 3 para achar uma vaga livre e marcar com pecaComp
}

// IA Nível Intermediário: Verifica se o jogador vai ganhar na próxima rodada e bloqueia. 
// Se não houver risco, faz uma jogada aleatória (chama a básica).
void jogadaComputadorIntermediaria(char tabuleiro[3][3], char pecaComp, char pecaJogador) {
    // TODO: Olhar linhas, colunas e diagonais atrás de 2 'X' e 1 ' ' para bloquear.
    // Se não achar nada, chama jogadaComputadorBasica(tabuleiro, pecaComp);
}
