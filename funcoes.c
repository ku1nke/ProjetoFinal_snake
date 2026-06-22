#include "funcoes.h"

Snake s1, s2;
Point food;
int foodVisible;
int highScoreSolo;
int highScoreP1;
int highScoreP2;
int gameMode;
int quitFlag = 0;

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
    printf("  "); // Стираем две ячейки, так как шаг по X теперь двойной
}

void loadHighScores() {
    FILE *fSolo = fopen("dados_solo.txt", "r");
    if (fSolo == NULL) {
        highScoreSolo = 0;
    } else {
        fscanf(fSolo, "%d", &highScoreSolo);
        fclose(fSolo);
    }

    FILE *fDuo = fopen("dados_duo.txt", "r");
    if (fDuo == NULL) {
        highScoreP1 = 0;
        highScoreP2 = 0;
    } else {
        fscanf(fDuo, "%d %d", &highScoreP1, &highScoreP2);
        fclose(fDuo);
    }
}

void saveHighScores() {
    if (gameMode == 1) {
        FILE *fSolo = fopen("dados_solo.txt", "w");
        if (fSolo != NULL) {
            fprintf(fSolo, "%d", highScoreSolo);
            fclose(fSolo);
        }
    } else if (gameMode == 2) {
        FILE *fDuo = fopen("dados_duo.txt", "w");
        if (fDuo != NULL) {
            fprintf(fDuo, "%d %d", highScoreP1, highScoreP2);
            fclose(fDuo);
        }
    }
}

void spawnFood() {
    int valid;
    do {
        valid = 1;
        // Координаты X теперь должны быть четными, чтобы совпадать с шагом змейки
        food.x = (rand() % ((WIDTH - 4) / 2) + 1) * 2;
        food.y = rand() % (HEIGHT - 2) + 1;
        
        for (int i = 0; i < s1.len; i++) {
            if (s1.body[i].x == food.x && s1.body[i].y == food.y) {
                valid = 0; break;
            }
        }
        if (valid && gameMode == 2) {
            for (int i = 0; i < s2.len; i++) {
                if (s2.body[i].x == food.x && s2.body[i].y == food.y) {
                    valid = 0; break;
                }
            }
        }
    } while (!valid);
    foodVisible = 1;
}

void drawBorder() {
    setColor(COL_BORDER);
    for (int x = 0; x < WIDTH; x += 2) {
        gotoxy(x, 0);       printf("##");
        gotoxy(x, HEIGHT);  printf("##");
    }
    for (int y = 0; y <= HEIGHT; y++) {
        gotoxy(0, y);           printf("##");
        gotoxy(WIDTH - 2, y);   printf("##");
    }
}

void drawTitle() {
    setColor(COL_TITLE);
    gotoxy(WIDTH + 3, 2); printf(" ____              _             ");
    gotoxy(WIDTH + 3, 3); printf("/ ___| _ __   __ _| | _____     ");
    gotoxy(WIDTH + 3, 4); printf("\\___ \\| '_ \\ / _` | |/ / _ \\    ");
    gotoxy(WIDTH + 3, 5); printf(" ___) | | | | (_| |   <  __/    ");
    gotoxy(WIDTH + 3, 6); printf("|____/|_| |_|\\__,_|_|\\_\\___|    ");
    setColor(COL_SCORE);
    gotoxy(WIDTH + 3, 8); printf("  S N E A K Y   S N A K E S     ");
    setColor(COL_WHITE);
}

void drawScoreBar() {
    setColor(COL_SCORE);
    if (gameMode == 1) {
        gotoxy(0, HEIGHT + 1);
        printf(" Score: %-4d  Best: %-4d ", s1.score, highScoreSolo);
    } else {
        gotoxy(0, HEIGHT + 1);
        setColor(COL_HEAD1);
        printf(" %s: %-3d (Best:%-3d) ", s1.player_name, s1.score, highScoreP1);
        setColor(COL_HEAD2);
        printf(" %s: %-3d (Best:%-3d) ", s2.player_name, s2.score, highScoreP2);
    }
    setColor(COL_WHITE);
}

void drawControls() {
    setColor(COL_WHITE);
    if (gameMode == 1) {
        gotoxy(WIDTH + 3, 12); printf("Controls:");
        gotoxy(WIDTH + 3, 13); printf("  W / Up Arrow");
        gotoxy(WIDTH + 3, 14); printf("  S / Down Arrow");
        gotoxy(WIDTH + 3, 15); printf("  A / Left Arrow");
        gotoxy(WIDTH + 3, 16); printf("  D / Right Arrow");
        gotoxy(WIDTH + 3, 17); printf("  Q - Quit Game");
    } else {
        setColor(COL_HEAD1);
        gotoxy(WIDTH + 3, 12); printf("Player 1 (Green):");
        setColor(COL_WHITE);
        gotoxy(WIDTH + 3, 13); printf("  W A S D");
        setColor(COL_HEAD2);
        gotoxy(WIDTH + 3, 15); printf("Player 2 (Yellow):");
        setColor(COL_WHITE);
        gotoxy(WIDTH + 3, 16); printf("  Arrow Keys");
        gotoxy(WIDTH + 3, 18); printf("  Q - Quit Game");
    }
}

void initSnake(Snake *sn, int startX, int startY, int dir, int headCol, int bodyCol, const char* name) {
    sn->len       = 3;
    sn->dir       = dir;
    sn->alive     = 1;
    sn->score     = 0;
    sn->colorHead = headCol;
    sn->colorBody = bodyCol;
    strcpy(sn->player_name, name);
    
    // Координата X старта должна быть четной
    int fixedX = (startX / 2) * 2;

    for (int i = 0; i < sn->len; i++) {
        if (dir == RIGHT) {
            sn->body[i].x = fixedX - (i * 2);
        } else if (dir == LEFT) {
            sn->body[i].x = fixedX + (i * 2);
        } else if (dir == UP) {
            sn->body[i].x = fixedX;
            sn->body[i].y = startY + i;
        } else if (dir == DOWN) {
            sn->body[i].x = fixedX;
            sn->body[i].y = startY - i;
        }
        sn->body[i].y = startY;
    }
}

void init() {
    foodVisible = 0;
    if (gameMode == 1) {
        initSnake(&s1, WIDTH / 2, HEIGHT / 2, RIGHT, COL_HEAD1, COL_BODY1, "Player 1");
    } else {
        initSnake(&s1, WIDTH / 4,       HEIGHT / 2, RIGHT, COL_HEAD1, COL_BODY1, "P1");
        initSnake(&s2, WIDTH * 3 / 4,   HEIGHT / 2, LEFT,  COL_HEAD2, COL_BODY2, "P2");
    }

    spawnFood();
    system("cls");
    drawBorder();
    drawTitle();
    drawScoreBar();
    drawControls();

    setColor(s1.colorHead);
    gotoxy(s1.body[0].x, s1.body[0].y); printf("O ");
    setColor(s1.colorBody);
    for (int i = 1; i < s1.len; i++) {
        gotoxy(s1.body[i].x, s1.body[i].y); printf("o ");
    }
    if (gameMode == 2) {
        setColor(s2.colorHead);
        gotoxy(s2.body[0].x, s2.body[0].y); printf("O ");
        setColor(s2.colorBody);
        for (int i = 1; i < s2.len; i++) {
            gotoxy(s2.body[i].x, s2.body[i].y); printf("o ");
        }
    }
}

void drawSnake(Snake *sn) {
    if (!sn->alive) return;
    setColor(sn->colorHead);
    gotoxy(sn->body[0].x, sn->body[0].y); printf("O ");
    setColor(sn->colorBody);
    for (int i = 1; i < sn->len; i++) {
        gotoxy(sn->body[i].x, sn->body[i].y); printf("o ");
    }
}

void draw() {
    if (foodVisible) {
        setColor(COL_FOOD);
        gotoxy(food.x, food.y); printf("@ ");
    }
    drawSnake(&s1);
    if (gameMode == 2) drawSnake(&s2);
    drawScoreBar();
    setColor(COL_WHITE);
}

void input() {
    while (_kbhit()) {
        int ch = _getch();
        if (ch == 0 || ch == 224) {
            ch = _getch();
            if (gameMode == 2 && s2.alive) {
                switch (ch) {
                    case 72: if (s2.dir != DOWN)  s2.dir = UP;    break;
                    case 80: if (s2.dir != UP)    s2.dir = DOWN;  break;
                    case 75: if (s2.dir != RIGHT) s2.dir = LEFT;  break;
                    case 77: if (s2.dir != LEFT)  s2.dir = RIGHT; break;
                }
            } else if (gameMode == 1 && s1.alive) {
                switch (ch) {
                    case 72: if (s1.dir != DOWN)  s1.dir = UP;    break;
                    case 80: if (s1.dir != UP)    s1.dir = DOWN;  break;
                    case 75: if (s1.dir != RIGHT) s1.dir = LEFT;  break;
                    case 77: if (s1.dir != LEFT)  s1.dir = RIGHT; break;
                }
            }
        } else {
            switch (ch) {
                case 'w': case 'W': if (s1.alive && s1.dir != DOWN)  s1.dir = UP;    break;
                case 's': case 'S': if (s1.alive && s1.dir != UP)    s1.dir = DOWN;  break;
                case 'a': case 'A': if (s1.alive && s1.dir != RIGHT) s1.dir = LEFT;  break;
                case 'd': case 'D': if (s1.alive && s1.dir != LEFT)  s1.dir = RIGHT; break;
                case 'q': case 'Q': quitFlag = 1; break;
            }
        }
    }
}

int cellOccupied(Snake *sn, int x, int y) {
    for (int i = 0; i < sn->len; i++) {
        if (sn->body[i].x == x && sn->body[i].y == y) return 1;
    }
    return 0;
}

void updateSnake(Snake *sn, Snake *other) {
    if (!sn->alive) return;

    Point newHead = sn->body[0];
    switch (sn->dir) {
        case UP:    newHead.y--; break;
        case DOWN:  newHead.y++; break;
        case LEFT:  newHead.x -= 2; break; // По горизонтали шаг теперь равен 2 ячейкам
        case RIGHT: newHead.x += 2; break; // Чтобы визуально скорость была равна вертикальной
    }

    // Проверка границ с учетом измененного шага по X
    if (newHead.x <= 0 || newHead.x >= WIDTH - 2 || newHead.y <= 0 || newHead.y >= HEIGHT) {
        sn->alive = 0; return;
    }

    if (cellOccupied(sn, newHead.x, newHead.y)) {
        sn->alive = 0; return;
    }

    if (other != NULL && cellOccupied(other, newHead.x, newHead.y)) {
        sn->alive = 0; return;
    }

    int tailX = sn->body[sn->len - 1].x;
    int tailY = sn->body[sn->len - 1].y;

    eraseCell(tailX, tailY);

    for (int i = sn->len - 1; i > 0; i--) {
        sn->body[i] = sn->body[i - 1];
    }
    sn->body[0] = newHead;

    if (foodVisible && newHead.x == food.x && newHead.y == food.y) {
        eraseCell(food.x, food.y);
        foodVisible = 0;

        if (sn->len < MAX_SNAKE) {
            sn->body[sn->len].x = tailX;
            sn->body[sn->len].y = tailY;
            sn->len++;
        }

        sn->score += 10;

        if (gameMode == 1) {
            if (sn->score > highScoreSolo) {
                highScoreSolo = sn->score;
                saveHighScores();
            }
        } else {
            if (strcmp(sn->player_name, "P1") == 0) {
                if (sn->score > highScoreP1) {
                    highScoreP1 = sn->score;
                    saveHighScores();
                }
            } else {
                if (sn->score > highScoreP2) {
                    highScoreP2 = sn->score;
                    saveHighScores();
                }
            }
        }

        spawnFood();
    }
}

void update() {
    if (gameMode == 1) {
        updateSnake(&s1, NULL);
    } else {
        updateSnake(&s1, &s2);
        updateSnake(&s2, &s1);
    }
}

int isGameOver() {
    if (quitFlag) return 1;
    if (gameMode == 1) return !s1.alive;
    return (!s1.alive || !s2.alive);
}

int gameOverScreen() {
    int bx = WIDTH / 2 - 14;
    int by = HEIGHT / 2 - 4;
    int w  = 29;

    setColor(COL_GAMEOVER);
    gotoxy(bx, by); printf("+");
    for (int i = 0; i < w; i++) printf("-");
    printf("+");

    gotoxy(bx, by+1); printf("|");
    setColor(COL_TITLE);
    gotoxy(bx+1, by+1);
    if (gameMode == 1 || (!s1.alive && !s2.alive))
        printf("       GAME OVER!            ");
    else if (!s1.alive)
        printf("     Player 2 Wins!          ");
    else
        printf("     Player 1 Wins!          ");
    setColor(COL_GAMEOVER);
    gotoxy(bx+w+1, by+1); printf("|");

    gotoxy(bx, by+2); printf("|");
    for (int i = 0; i < w; i++) printf("-");
    printf("|");

    gotoxy(bx, by+3); printf("|");
    setColor(COL_SCORE);
    if (gameMode == 1) {
        gotoxy(bx+1, by+3);
        printf("  Score: %-5d  Best: %-5d", s1.score, highScoreSolo);
    } else {
        gotoxy(bx+1, by+3);
        printf("  P1: %-5d  P2: %-5d        ", s1.score, s2.score);
    }
    setColor(COL_GAMEOVER);
    gotoxy(bx+w+1, by+3); printf("|");

    gotoxy(bx, by+4); printf("|");
    for (int i = 0; i < w; i++) printf("-");
    printf("|");

    gotoxy(bx, by+5); printf("|");
    setColor(COL_SELECTED);
    gotoxy(bx+1, by+5); printf("  [R] -> Play Again           ");
    setColor(COL_GAMEOVER);
    gotoxy(bx+w+1, by+5); printf("|");

    gotoxy(bx, by+6); printf("|");
    setColor(COL_WHITE);
    gotoxy(bx+1, by+6); printf("  [Q] -> Return to Menu       ");
    setColor(COL_GAMEOVER);
    gotoxy(bx+w+1, by+6); printf("|");

    gotoxy(bx, by+7); printf("+");
    for (int i = 0; i < w; i++) printf("-");
    printf("+");

    setColor(COL_WHITE);

    while (1) {
        int ch = _getch();
        if (ch == 'r' || ch == 'R') return 1;
        if (ch == 'q' || ch == 'Q') return 0;
    }
}

int showMenu() {
    system("cls");
    hideCursor();

    setColor(COL_TITLE);
    gotoxy(10, 3); printf("  ____              _             ");
    gotoxy(10, 4); printf(" / ___| _ __   __ _| | _____     ");
    gotoxy(10, 5); printf(" \\___ \\| '_ \\ / _` | |/ / _ \\   ");
    gotoxy(10, 6); printf("  ___) | | | | (_| |   <  __/    ");
    gotoxy(10, 7); printf(" |____/|_| |_|\\__,_|_|\\_\\___|   ");

    setColor(COL_SCORE);
    gotoxy(13, 9); printf("S N E A K Y   S N A K E S");

    int mx = 12, my = 11, mw = 28;
    setColor(COL_BORDER);
    gotoxy(mx, my); printf("+");
    for (int i = 0; i < mw; i++) printf("-");
    printf("+");

    gotoxy(mx, my+1); printf("|");
    setColor(COL_WHITE);
    gotoxy(mx+1, my+1); printf("    Select Options:         ");
    setColor(COL_BORDER);
    gotoxy(mx+mw+1, my+1); printf("|");

    gotoxy(mx, my+2); printf("|");
    for (int i = 0; i < mw; i++) printf("-");
    printf("|");

    const char *items[] = {
        "  [1]  Single Player        ",
        "  [2]  Two Players          ",
        "  [3]  Highscores           ",
        "  [Q]  Exit Game            "
    };
    int colors[] = { COL_SELECTED, COL_HEAD2, COL_TITLE, COL_GAMEOVER };

    for (int i = 0; i < 4; i++) {
        setColor(COL_BORDER);
        gotoxy(mx, my+3+i); printf("|");
        setColor(colors[i]);
        gotoxy(mx+1, my+3+i); printf("%s", items[i]);
        setColor(COL_BORDER);
        gotoxy(mx+mw+1, my+3+i); printf("|");
    }

    setColor(COL_BORDER);
    gotoxy(mx, my+7); printf("+");
    for (int i = 0; i < mw; i++) printf("-");
    printf("+");

    setColor(COL_WHITE);
    gotoxy(mx, my+9); printf(" Mode 1: WASD or Arrow Keys");
    gotoxy(mx, my+10); printf(" Mode 2: P1=WASD, P2=Arrows");

    setColor(COL_WHITE);

    while (1) {
        int ch = _getch();
        if (ch == '1') return 1;
        if (ch == '2') return 2;
        if (ch == '3') return 3;
        if (ch == 'q' || ch == 'Q') return 0;
    }
}

void showHighscoresScreen() {
    system("cls");
    
    setColor(COL_TITLE);
    gotoxy(10, 3); printf("  _   _ _       _     ____                               ");
    gotoxy(10, 4); printf(" | | | (_) __ _| |__ / ___|  ___ ___  _ __ ___  ___  ___ ");
    gotoxy(10, 5); printf(" | |_| | |/ _` | '_ \\\\___ \\ / __/ _ \\| '__/ _ \\/ __|/ __|");
    gotoxy(10, 6); printf(" |  _  | | (_| | | | |___) | (_| (_) | | |  __/\\__ \\\\__ \\");
    gotoxy(10, 7); printf(" |_| |_|_|\\__, |_| |_|____/ \\___\\___/|_|  \\___||___/|___/");
    gotoxy(10, 8); printf("          |___/                                          ");

    int hx = 15, hy = 11, hw = 34;
    setColor(COL_BORDER);
    gotoxy(hx, hy); printf("+");
    for (int i = 0; i < hw; i++) printf("-");
    printf("+");

    gotoxy(hx, hy+1); printf("|");
    setColor(COL_SELECTED);
    gotoxy(hx+2, hy+1); printf("Solo Mode Highscore: %-5d", highScoreSolo);
    setColor(COL_BORDER);
    gotoxy(hx+hw+1, hy+1); printf("|");

    gotoxy(hx, hy+2); printf("|");
    for (int i = 0; i < hw; i++) printf("-");
    printf("|");

    gotoxy(hx, hy+3); printf("|");
    setColor(COL_HEAD1);
    gotoxy(hx+2, hy+3); printf("Duo Mode Player 1:   %-5d", highScoreP1);
    setColor(COL_BORDER);
    gotoxy(hx+hw+1, hy+3); printf("|");

    gotoxy(hx, hy+4); printf("|");
    setColor(COL_HEAD2);
    gotoxy(hx+2, hy+4); printf("Duo Mode Player 2:   %-5d", highScoreP2);
    setColor(COL_BORDER);
    gotoxy(hx+hw+1, hy+4); printf("|");

    gotoxy(hx, hy+5); printf("+");
    for (int i = 0; i < hw; i++) printf("-");
    printf("+");

    setColor(COL_WHITE);
    gotoxy(hx, hy+7); printf("Press any key to return to Main Menu...");
    _getch();
}