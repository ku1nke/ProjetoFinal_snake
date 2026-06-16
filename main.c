#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH  40
#define HEIGHT 20
#define MAX_SNAKE 800

#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char nome[50];
    int score;
} Registro;

Point snake[MAX_SNAKE];
int snakeLen;
int dir;
Point food;
int foodVisible;
int score;
int gameOver;

char currentPlayer[50] = "Anonimo";
Registro tabela[50];
int totalRegistros = 0;

void hideCursor() {
    CONSOLE_CURSOR_INFO ci = {1, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

void gotoxy(int x, int y) {
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void eraseCell(int x, int y) {
    gotoxy(x, y);
    printf(" ");
}

void spawnFood() {
    int valid;
    do {
        valid = 1;
        food.x = rand() % (WIDTH - 2) + 1;
        food.y = rand() % (HEIGHT - 2) + 1;
        for (int i = 0; i < snakeLen; i++) {
            if (snake[i].x == food.x && snake[i].y == food.y) {
                valid = 0;
                break;
            }
        }
    } while (!valid);
    foodVisible = 1;
}

void drawBorder() {
    setColor(9);
    for (int x = 0; x < WIDTH; x++) {
        gotoxy(x, 0);      printf("#");
        gotoxy(x, HEIGHT); printf("#");
    }        
    for (int y = 0; y <= HEIGHT; y++) {
        gotoxy(0, y);          printf("#");
        gotoxy(WIDTH - 1, y);  printf("#");
    }
}

void drawTitle() {
    setColor(13);
    gotoxy(WIDTH + 3, 2);  printf("  _____                        _             ");
    gotoxy(WIDTH + 3, 3);  printf(" / ____|                      | |            ");
    gotoxy(WIDTH + 3, 4);  printf("| (___  _ __   ___  ___  _ __| | _____ _ __ ");
    gotoxy(WIDTH + 3, 5);  printf(" \\___ \\| '_ \\ / _ \\/ _ \\| '__| |/ / _ \\ '__|");
    gotoxy(WIDTH + 3, 6);  printf(" ____) | | | |  __/ (_) | |  |   <  __/ |   ");
    gotoxy(WIDTH + 3, 7);  printf("|_____/|_| |_|\\___|\\___/|_|  |_|\\_\\___|_|   ");
    setColor(11);
    gotoxy(WIDTH + 3, 9);  printf("      S N E A K Y   S N A K E S");
    setColor(7);
}

void drawScoreBar() {
    setColor(14);
    gotoxy(0, HEIGHT + 1);
    printf(" Jogador: %s | Score: %-6d ", currentPlayer, score);
    setColor(7);
}

void initGame() {
    snakeLen = 3;
    dir = RIGHT;
    score = 0;
    gameOver = 0;
    foodVisible = 0;
    for (int i = 0; i < snakeLen; i++) {
        snake[i].x = WIDTH / 2 - i;
        snake[i].y = HEIGHT / 2;
    }
    spawnFood();
    system("cls");
    drawBorder();
    drawTitle();
    drawScoreBar();
    setColor(10);
    gotoxy(snake[0].x, snake[0].y);
    printf("O");
    setColor(2);                       
    for (int i = 1; i < snakeLen; i++) {
        gotoxy(snake[i].x, snake[i].y);
        printf("o");
    }
}

void drawGame() {
    if (foodVisible) {
        setColor(12);
        gotoxy(food.x, food.y);
        printf("@");
    }
    setColor(10);
    gotoxy(snake[0].x, snake[0].y);
    printf("O");
    setColor(2);
    for (int i = 1; i < snakeLen; i++) {
        gotoxy(snake[i].x, snake[i].y);
        printf("o");
    }
    drawScoreBar();
    setColor(7);
}

void inputGame() {
    if (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            ch = _getch();
            switch (ch) {
                case 72: if (dir != DOWN)  dir = UP;    break;
                case 80: if (dir != UP)    dir = DOWN;  break;
                case 75: if (dir != RIGHT) dir = LEFT;  break;
                case 77: if (dir != LEFT)  dir = RIGHT; break;
            }
        } else {
            switch (ch) {
                case 'w': case 'W': if (dir != DOWN)  dir = UP;    break;
                case 's': case 'S': if (dir != UP)    dir = DOWN;  break;
                case 'a': case 'A': if (dir != RIGHT) dir = LEFT;  break;  
                case 'd': case 'D': if (dir != LEFT)  dir = RIGHT; break;
                case 'q': case 'Q': gameOver = 1; break;
            }
        }
    }
}

void updateGame() {
    Point newHead = snake[0];
    switch (dir) {
        case UP:    newHead.y--; break;
        case DOWN:  newHead.y++; break;
        case LEFT:  newHead.x--; break;
        case RIGHT: newHead.x++; break;
    }
    if (newHead.x <= 0 || newHead.x >= WIDTH - 1 || newHead.y <= 0 || newHead.y >= HEIGHT) { 
        gameOver = 1;
        return;
    }
    for (int i = 0; i < snakeLen; i++) {
        if (snake[i].x == newHead.x && snake[i].y == newHead.y) {
            gameOver = 1;
            return;
        }
    }
    int tailX = snake[snakeLen - 1].x;
    int tailY = snake[snakeLen - 1].y;
    eraseCell(tailX, tailY);
    for (int i = snakeLen - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }
    snake[0] = newHead;
    if (foodVisible && newHead.x == food.x && newHead.y == food.y) {
        eraseCell(food.x, food.y);
        foodVisible = 0;
        if (snakeLen < MAX_SNAKE) {
            snake[snakeLen].x = tailX;
            snake[snakeLen].y = tailY;  
            snakeLen++;
        }
        score += 10;
        spawnFood();
    }
}

int gameOverScreen() {
    int bx = WIDTH / 2 - 12;
    int by = HEIGHT / 2 - 3;
    setColor(12);
    gotoxy(bx,     by);     printf("+-----------------------+");
    gotoxy(bx,     by + 1); printf("|      GAME OVER!       |");
    gotoxy(bx,     by + 2); printf("|                       |");
    setColor(14);
    gotoxy(bx,     by + 2); printf("|");
    gotoxy(bx + 1, by + 2); printf("  Score: %-14d", score);
    gotoxy(bx + 24, by + 2); printf("|");
    setColor(12);
    gotoxy(bx,     by + 3); printf("|                       |");
    setColor(10);
    gotoxy(bx,     by + 3); printf("|");
    gotoxy(bx + 1, by + 3); printf("  [R] - Jogar de Novo    ");
    gotoxy(bx + 24, by + 3); printf("|");
    setColor(7);
    gotoxy(bx,     by + 4); printf("|");
    gotoxy(bx + 1, by + 4); printf("  [Q] - Voltar ao Menu   ");
    gotoxy(bx + 24, by + 4); printf("|");
    setColor(12);
    gotoxy(bx,     by + 5); printf("+-----------------------+");
    setColor(7);
    while (1) {
        int ch = _getch();
        if (ch == 'r' || ch == 'R') return 1;
        if (ch == 'q' || ch == 'Q') return 0;
    }
}

void loadRecords() {
    FILE *f = fopen("dados.txt", "r");
    if (f == NULL) return;
    totalRegistros = 0;
    while (fscanf(f, "%[^;];%d\n", tabela[totalRegistros].nome, &tabela[totalRegistros].score) == 2) {
        totalRegistros++;
    }
    fclose(f);
}

void saveRecords() {
    FILE *f = fopen("dados.txt", "w");
    if (f == NULL) return;
    for (int i = 0; i < totalRegistros; i++) {
        fprintf(f, "%s;%d\n", tabela[i].nome, tabela[i].score);
    }
    fclose(f);
}

void runSnakeGame() {
    system("cls");
    printf("Nome do Jogador para esta partida: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    fgets(currentPlayer, 50, stdin);
    currentPlayer[strcspn(currentPlayer, "\n")] = 0;
    hideCursor();
    while (1) {
        initGame();
        while (!gameOver) {
            inputGame();
            updateGame();
            drawGame();
            Sleep(110);
        }
        int encontrado = 0;
        for (int i = 0; i < totalRegistros; i++) {
            if (strcmp(tabela[i].nome, currentPlayer) == 0) {
                if (score > tabela[i].score) {
                    tabela[i].score = score;
                }
                encontrado = 1;
                break;
            }
        }
        if (!encontrado && totalRegistros < 50) {
            strcpy(tabela[totalRegistros].nome, currentPlayer);
            tabela[totalRegistros].score = score;
            totalRegistros++;
        }
        saveRecords();
        if (!gameOverScreen()) break;
    }
}

void criarRegistro() {
    system("cls");
    if (totalRegistros >= 50) {
        printf("Tabela cheia!\n");
        system("pause");
        return;
    }
    printf("=== CRIAR REGISTRO ===\n");
    printf("Nome do Jogador: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    fgets(tabela[totalRegistros].nome, 50, stdin);
    tabela[totalRegistros].nome[strcspn(tabela[totalRegistros].nome, "\n")] = 0;
    printf("Pontuacao Inicial: ");
    scanf("%d", &tabela[totalRegistros].score);
    totalRegistros++;
    saveRecords();
    printf("Registro adicionado com sucesso!\n");
    system("pause");
}

void listarRegistros() {
    system("cls");
    printf("=== TABELA DE RECORDES (READ) ===\n");
    if (totalRegistros == 0) {
        printf("Nenhum recorde registrado.\n");
    } else {
        for (int i = 0; i < totalRegistros; i++) {
            printf("%d. %-20s - %d pontos\n", i + 1, tabela[i].nome, tabela[i].score);
        }
    }
    printf("=================================\n");
    system("pause");
}

void atualizarRegistro() {
    system("cls");
    char busca[50];
    printf("=== ATUALIZAR RECORD (UPDATE) ===\n");
    printf("Nome do jogador a alterar: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    fgets(busca, 50, stdin);
    busca[strcspn(busca, "\n")] = 0;
    int idx = -1;
    for (int i = 0; i < totalRegistros; i++) {
        if (strcmp(tabela[i].nome, busca) == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("Jogador nao encontrado.\n");
    } else {
        printf("Novo Score para %s: ", tabela[idx].nome);
        scanf("%d", &tabela[idx].score);
        saveRecords();
        printf("Registro updated!\n");
    }
    system("pause");
}

void eliminarRegistro() {
    system("cls");
    char busca[50];
    printf("=== ELIMINAR RECORD (DELETE) ===\n");
    printf("Nome do jogador a eliminar: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    fgets(busca, 50, stdin);
    busca[strcspn(busca, "\n")] = 0;
    int idx = -1;
    for (int i = 0; i < totalRegistros; i++) {
        if (strcmp(tabela[i].nome, busca) == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("Jogador nao encontrado.\n");
    } else {
        for (int i = idx; i < totalRegistros - 1; i++) {
            tabela[i] = tabela[i + 1];
        }
        totalRegistros--;
        saveRecords();
        printf("Jogador eliminado da tabela.\n");
    }
    system("pause");
}

void ordenarRegistros() {
    system("cls");
    printf("=== ORDENAR TABELA (ALGORITMO) ===\n");
    for (int i = 0; i < totalRegistros - 1; i++) {
        for (int j = 0; j < totalRegistros - i - 1; j++) {
            if (tabela[j].score < tabela[j + 1].score) {
                Registro temp = tabela[j];
                tabela[j] = tabela[j + 1];
                tabela[j + 1] = temp;
            }
        }
    }
    printf("Tabela ordenada por pontos com sucesso!\n");
    system("pause");
}

int main() {
    srand((unsigned)time(NULL));
    loadRecords();
    int opcao;
    Point *ptr1;
    Point *ptr2;
    Point p1 = {0, 0};
    Point p2 = {WIDTH, HEIGHT};
    ptr1 = &p1;
    ptr2 = &p2;
    ptr1->x = 5;
    ptr2->y = 5;
    do {
        system("cls");
        printf("=== MENU DO PROJETO - JOGO SNAKE ===\n");
        printf("1. JOGAR SNAKE (Modo Jogo)\n");
        printf("2. Inserir Recorde Manualmente (Create)\n");
        printf("3. Ver Tabela de Recordes (Read)\n");
        printf("4. Alterar Recorde de Jogador (Update)\n");
        printf("5. Remover Jogador da Tabela (Delete)\n");
        printf("6. Ordenar Tabela por Pontuacao (Algoritmo)\n");
        printf("0. Sair\n");
        printf("====================================\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            opcao = -1;
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
        switch (opcao) {
            case 1: runSnakeGame(); break;
            case 2: criarRegistro(); break;
            case 3: listarRegistros(); break;
            case 4: atualizarRegistro(); break;
            case 5: eliminarRegistro(); break;
            case 6: ordenarRegistros(); break;
        }
    } while (opcao != 0);
    return 0;
}