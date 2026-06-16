#include <stdio.h>
#include <stdlib.h>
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
    int x, y;
} Point;

Point snake[MAX_SNAKE];
int snakeLen;
int dir;
Point food;
int foodVisible;   // 1 = еда на поле, 0 = съедена (ещё не заспавнена)
int score;
int highScore;
int gameOver;

void loadHighScore() {
    FILE *f = fopen("highscore.txt", "r");

    if (f == NULL) {
        highScore = 0;
        return;
    }

    fscanf(f, "%d", &highScore);
    fclose(f);
}

void saveHighScore() {
    FILE *f = fopen("highscore.txt", "w");

    if (f == NULL)
        return;

    fprintf(f, "%d", highScore);
    fclose(f);
}

void saveGameResult(int score) {
    FILE *f = fopen("results.txt", "a");

    if (f == NULL)
        return;

    fprintf(f, "Score: %d\n", score);

    fclose(f);
}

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
    setColor(13); // фиолетовый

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
    printf(" Score: %-6d  Best: %-6d ", score, highScore);
    setColor(7);
}

void init() {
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

    // Draw initial snake
    setColor(10);
    gotoxy(snake[0].x, snake[0].y);
    printf("O");
    setColor(2);
    for (int i = 1; i < snakeLen; i++) {
        gotoxy(snake[i].x, snake[i].y);
        printf("o");
    }
}




void draw() {
    // Food
    if (foodVisible) {
        setColor(12);
        gotoxy(food.x, food.y);
        printf("@");
    }

    // Head
    setColor(10);
    gotoxy(snake[0].x, snake[0].y);
    printf("O");

    // Body
    setColor(2);
    for (int i = 1; i < snakeLen; i++) {
        gotoxy(snake[i].x, snake[i].y);
        printf("o");
    }

    drawScoreBar();
    setColor(7);
}

void input() {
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

void update() {
    Point newHead = snake[0];

    switch (dir) {
        case UP:    newHead.y--; break;
        case DOWN:  newHead.y++; break;
        case LEFT:  newHead.x--; break;
        case RIGHT: newHead.x++; break;
    }

    // Wall collision
    if (newHead.x <= 0 || newHead.x >= WIDTH - 1 ||
        newHead.y <= 0 || newHead.y >= HEIGHT) {
        gameOver = 1;
        return;
    }

    // Self collision
    for (int i = 0; i < snakeLen; i++) {
        if (snake[i].x == newHead.x && snake[i].y == newHead.y) {
            gameOver = 1;
            return;
        }
    }

    // Save tail BEFORE shifting
    int tailX = snake[snakeLen - 1].x;
    int tailY = snake[snakeLen - 1].y;

    // Always erase old tail position on screen first
    eraseCell(tailX, tailY);

    // Shift body
    for (int i = snakeLen - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }
    snake[0] = newHead;

    // Eat food?
    if (foodVisible && newHead.x == food.x && newHead.y == food.y) {
        // Стираем еду с поля
        eraseCell(food.x, food.y);
        foodVisible = 0;

        // Grow: restore saved tail back into array
        if (snakeLen < MAX_SNAKE) {
            snake[snakeLen].x = tailX;
            snake[snakeLen].y = tailY;
            snakeLen++;
        }

        score += 10;
        if (score > highScore) {
        highScore = score;
        saveHighScore();
        }
        spawnFood();
    }
}


// Возвращает: 1 = играть снова, 0 = выход
int gameOverScreen() {
    // Рамка сообщения
    int bx = WIDTH / 2 - 12;
    int by = HEIGHT / 2 - 3;

    setColor(12);
    gotoxy(bx,     by);     printf("+-----------------------+");
    gotoxy(bx,     by + 1); printf("|      GAME OVER!       |");
    gotoxy(bx,     by + 2); printf("|                       |");
    setColor(14);
    gotoxy(bx,     by + 2);
    printf("|");
    gotoxy(bx + 1, by + 2);
    printf("  Score: %-5d Best:%-5d", score, highScore);
    gotoxy(bx + 24, by + 2); printf("|");
    setColor(12);
    gotoxy(bx,     by + 3); printf("|                       |");
    setColor(10);
    gotoxy(bx,     by + 3);
    printf("|");
    gotoxy(bx + 1, by + 3);
    printf("  [R] - restart game     ");
    gotoxy(bx + 24, by + 3); printf("|");
    setColor(7);
    gotoxy(bx,     by + 4);
    printf("|");
    gotoxy(bx + 1, by + 4);
    printf("  [Q] - quit game         ");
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

int main() {
    srand((unsigned)time(NULL));

    loadHighScore();

    hideCursor();

    while (1) {
        init();

        while (!gameOver) {
            input();
            update();
            draw();
            Sleep(110);
        }

        if (!gameOverScreen()) break;
    }

    system("cls");
    setColor(7);
    gotoxy(0, 0);
    printf("Thanks for the game, your best score %d\n", highScore);
    return 0;
}