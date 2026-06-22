#ifndef FUNCOES_H
#define FUNCOES_H

// Подключение стандартных библиотек C и Windows API
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>     // Для функций _kbhit() и _getch() (ввод без Enter)
#include <windows.h>   // Для управления курсором, цветом и задержкой Sleep()
#include <time.h>      // Для инициализации генератора случайных чисел
#include <string.h>    // Для работы со строками (strcpy, strcmp)

// Размеры игрового поля (консольного окна)
#define WIDTH      42
#define HEIGHT     22
#define MAX_SNAKE  800 // Максимально возможная длина змейки

// Коды направлений движения змейки
#define UP    0
#define DOWN  1
#define LEFT  2
#define RIGHT 3

// Цветовые коды консоли Windows
#define COL_BORDER     9   // Синий (рамка)
#define COL_HEAD1     10   // Ярко-зеленый (голова игрока 1)
#define COL_BODY1      2   // Темно-зеленый (тело игрока 1)
#define COL_HEAD2     14   // Желтый (голова игрока 2)
#define COL_BODY2      6   // Коричневый/оранжевый (тело игрока 2)
#define COL_FOOD      12   // Красный (еда)
#define COL_SCORE     11   // Голубой (интерфейс очков)
#define COL_TITLE     13   // Фиолетовый (логотип)
#define COL_MENU      15   // Белый яркий (текст меню)
#define COL_SELECTED  10   // Зеленый (выбранный пункт)
#define COL_GAMEOVER  12   // Красный (окно конца игры)
#define COL_WHITE      7   // Обычный белый

// Структура для хранения координат одной точки на экране
typedef struct {
    int x, y;
} Point;

// Главная структура змейки
typedef struct {
    Point body[MAX_SNAKE]; // Массив точек, образующих тело
    int len;               // Текущая длина змейки
    int dir;               // Текущее направление движения
    int alive;             // Флаг: 1 — жива, 0 — погибла
    int score;             // Очки этого игрока в текущей сессии
    int colorHead;         // Цвет головы
    int colorBody;         // Цвет тела
    char player_name[20];  // Имя игрока (для выполнения требования работы со Strings)
} Snake;

// Объявление глобальных переменных (extern означает, что они выделены в funcoes.c)
extern Snake s1, s2;
extern Point food;
extern int foodVisible;
extern int highScoreSolo;
extern int highScoreP1;
extern int highScoreP2;
extern int gameMode;
extern int quitFlag;

// Прототипы всех функций программы
void hideCursor();
void gotoxy(int x, int y);
void setColor(int color);
void eraseCell(int x, int y);
void loadHighScores();
void saveHighScores();
void spawnFood();
void drawBorder();
void drawTitle();
void drawScoreBar();
void drawControls();
void initSnake(Snake *sn, int startX, int startY, int dir, int headCol, int bodyCol, const char* name);
void init();
void drawSnake(Snake *sn);
void draw();
void input();
int cellOccupied(Snake *sn, int x, int y);
void updateSnake(Snake *sn, Snake *other);
void update();
int isGameOver();
int gameOverScreen();
int showMenu();
void showHighscoresScreen();

#endif