#include "funcoes.c"

int main() {
    srand((unsigned)time(NULL));
    loadHighScores();
    hideCursor();

    while (1) {
        gameMode = showMenu();
        if (gameMode == 0) break;
        
        if (gameMode == 3) {
            showHighscoresScreen();
            continue;
        }

        while (1) {
            quitFlag = 0;
            init();

            while (!isGameOver()) {
                input();
                update();
                draw();
                Sleep(140); // Скорость уменьшена (было 100, стало 140 миллисекунд)
            }

            if (!gameOverScreen()) break;
        }
    }

    system("cls");
    setColor(COL_WHITE);
    gotoxy(0, 0);
    printf("Thanks for playing!\n");
    return 0;
}