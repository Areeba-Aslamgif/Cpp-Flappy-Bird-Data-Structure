#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

#define WIN_WIDTH 70
#define SCREEN_WIDTH 90
#define SCREEN_HEIGHT 26
#define GAP_SIZE 7
#define PIPE_SPEED 2

using namespace std;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD CursorPosition;

int birdPos, score, pipePos[2], gapPos[2];
bool pipeFlag[2];
bool evilPipe[2] = {false, false};
int evilPipeDir[2] = {1, 1}; // Direction of evil pipes (1 = down, -1 = up)
int normalPipeCounter = 0; // Tracks the number of normal pipes before an evil pipe

char bird[2][6] = {{'/', '-', '-', 'o', '\\', ' '}, {'|', '_', '_', '_', ' ', '>'}};

void setCursorVisibility(bool visible);
void gotoxy(int x, int y);
void drawBird();
void eraseBird();
void drawPipe(int ind);
void erasePipe(int ind);
void genPipe(int ind);
void updateScore();
bool collision();
void gameover();
void instructions();
void setup();
void play();
void mainMenu();

int main() {
    srand(time(0));
    setCursorVisibility(false);
    mainMenu();
    return 0;
}

void mainMenu() {
    while (true) {
        system("cls");
        gotoxy(10, 5); cout << " -------------------------- ";
        gotoxy(10, 6); cout << " |      Flappy Bird       | ";
        gotoxy(10, 7); cout << " --------------------------";
        gotoxy(10, 9); cout << "1. Start Game";
        gotoxy(10, 10); cout << "2. Instructions";
        gotoxy(10, 11); cout << "3. Quit";
        gotoxy(10, 13); cout << "Select option: ";

        char op = _getch();
        if (op == '1') play();
        else if (op == '2') instructions();
        else if (op == '3') exit(0);
    }
}

void setup() {
    birdPos = 6; 
    score = 0;
    pipePos[0] = pipePos[1] = 4;
    pipeFlag[0] = true; 
    pipeFlag[1] = false;
    evilPipe[0] = evilPipe[1] = false;
    evilPipeDir[0] = evilPipeDir[1] = 1;
    normalPipeCounter = 0; // Reset normal pipe counter
    genPipe(0); 
    genPipe(1);
}

void play() {
    system("cls");
    setup();
    while (true) {
        if (_kbhit() && _getch() == ' ') birdPos -= 3; // Bird jump on space
        drawBird(); drawPipe(0); drawPipe(1);

        if (collision()) { gameover(); return; }
        Sleep(100);

        eraseBird(); erasePipe(0); erasePipe(1);
        birdPos++; 
        pipePos[0] += PIPE_SPEED;

        // Update evil pipes
        for (int i = 0; i < 2; i++) {
            if (evilPipe[i]) {
                gapPos[i] += evilPipeDir[i];
                if (gapPos[i] <= 1 || gapPos[i] + GAP_SIZE >= SCREEN_HEIGHT - 1) 
                    evilPipeDir[i] *= -1; // Reverse direction
            }
        }

        if (pipePos[0] > 68) {
            score++; 
            pipePos[0] = 4; 
            genPipe(0);
        }
    }
}

void instructions() {
    system("cls");
    cout << "Instructions:\n";
    cout << "----------------\n";
    cout << "Press the spacebar to make the bird fly.\n";
    cout << "Avoid hitting the pipes to score points.\n";
    cout << "Beware of Evil Pipes:\n";
    cout << " - Evil Pipes move up and down, making them harder to avoid.\n";
    cout << "Press any key to return to the main menu...";
    _getch();
}

void drawBird() {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 6; j++)
            gotoxy(2 + j, birdPos + i), cout << bird[i][j];
}

void eraseBird() {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 6; j++)
            gotoxy(2 + j, birdPos + i), cout << " ";
}

void drawPipe(int ind) {
    const char* symbol = (evilPipe[ind]) ? "###" : "***"; // Use a constant char pointer for symbols
    for (int i = 0; i < gapPos[ind]; i++) 
        gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << symbol;
    for (int i = gapPos[ind] + GAP_SIZE; i < SCREEN_HEIGHT - 1; i++) 
        gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << symbol;
}

void erasePipe(int ind) {
    for (int i = 0; i < gapPos[ind]; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "   ";
    for (int i = gapPos[ind] + GAP_SIZE; i < SCREEN_HEIGHT - 1; i++) gotoxy(WIN_WIDTH - pipePos[ind], i + 1), cout << "   ";
}

void genPipe(int ind) {
    gapPos[ind] = 3 + rand() % (SCREEN_HEIGHT - GAP_SIZE - 3);

    // Logic to ensure one evil pipe after every 3 normal pipes
    if (normalPipeCounter < 3) {
        evilPipe[ind] = false; // Generate normal pipe
        normalPipeCounter++;
    } else {
        evilPipe[ind] = true;  // Generate evil pipe
        normalPipeCounter = 0; // Reset counter
    }
}

void updateScore() {
    gotoxy(WIN_WIDTH + 7, 5); cout << "Score: " << score;
}

bool collision() {
    return pipePos[0] >= 61 && (birdPos < gapPos[0] || birdPos > gapPos[0] + GAP_SIZE);
}

void gameover() {
    system("cls");
    cout << "\n\n\tGame Over! Score: " << score << "\n\tPress any key to go back to menu.\n";
    _getch();
}

void setCursorVisibility(bool visible) {
    CONSOLE_CURSOR_INFO info;
    info.bVisible = visible; info.dwSize = 20;
    SetConsoleCursorInfo(console, &info);
}

void gotoxy(int x, int y) {
    CursorPosition.X = x; 
    CursorPosition.Y = y; 
    SetConsoleCursorPosition(console, CursorPosition);
}

