#include <graphics.h>
#include <vector>
#include <stdio.h>
#include <time.h>

using namespace std;

// Difficulty and Global States
enum Difficulty { LOW = 200, NORMAL = 150, HIGH = 80 };
int x1, y1, fruitX, fruitY, currentScore, highScore, level, speed;
char direction, lastDir;
bool playing, paused, inMenu = true, inDiffMenu = false;
Difficulty currentDifficulty = NORMAL;
vector<int> sx, sy;

// File System for High Score
void handleScore(bool save) {
    FILE *f = fopen("snake_hs.txt", save ? "w" : "r");
    if (f) {
        if (save) fprintf(f, "%d", highScore);
        else fscanf(f, "%d", &highScore);
        fclose(f);
    }
}

// Full Game Initialization
void resetGame() {
    x1 = 30; y1 = 170; direction = lastDir = 'd';
    currentScore = 0; level = 1; speed = (int)currentDifficulty;
    playing = true; paused = false;
    sx.clear(); sy.clear();
    for (int i = 0; i < 3; i++) { sx.push_back(x1 - (i * 10)); sy.push_back(y1); }
    srand(time(NULL));
    fruitX = (rand() % 33 + 1) * 10;
    fruitY = (rand() % 28 + 5) * 10;
}

// Help Center
void showHelp() {
    cleardevice();
    setbkcolor(BLACK);
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(90, 20, "CONTROLS & SIGNS");
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(CYAN); outtextxy(20, 60, "[ DIRECTIONAL CONTROLS ]"); setcolor(WHITE);
    outtextxy(30, 80,  "( ^ ) UP:    Press 'W' or UP ARROW");
    outtextxy(30, 100, "( v ) DOWN:  Press 'S' or DOWN ARROW");
    outtextxy(30, 120, "( < ) LEFT:  Press 'A' or LEFT ARROW");
    outtextxy(30, 140, "( > ) RIGHT: Press 'D' or RIGHT ARROW");
    setcolor(CYAN); outtextxy(20, 180, "[ GAME ACTIONS ]"); setcolor(WHITE);
    outtextxy(30, 200, "[ SPACE ] : PAUSE / CONTINUE Game");
    outtextxy(30, 220, "[ ESC ]   : EXIT to Main Menu");
    setcolor(CYAN); outtextxy(20, 270, "[ GAME RULES ]"); setcolor(WHITE);
    outtextxy(30, 290, "- Level up every 50 points.");
    outtextxy(30, 310, "- Speed increases with levels.");
    setcolor(GREEN);
    outtextxy(50, 370, "Press any key to go back...");
    getch();
}

void showHighScore() {
    cleardevice();
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(90, 120, "ALL-TIME BEST");
    setcolor(WHITE);
    char hs[30]; sprintf(hs, "%d POINTS", highScore);
    outtextxy(110, 180, hs);
    getch();
}

// Rendering Engine (Snake with Eyes)
void render() {
    setfillstyle(SOLID_FILL, GREEN);
    bar(1, 31, 349, 353);
    setcolor(RED); setfillstyle(SOLID_FILL, RED);
    fillellipse(fruitX + 5, fruitY + 5, 5, 5);
    for (size_t i = 0; i < sx.size(); i++) {
        setcolor(YELLOW); setfillstyle(SOLID_FILL, YELLOW);
        fillellipse(sx[i] + 5, sy[i] + 5, 5, 5);
        if (i == 0) {
            setcolor(WHITE); setfillstyle(SOLID_FILL, WHITE);
            fillellipse(sx[i] + 3, sy[i] + 3, 2, 2);
            fillellipse(sx[i] + 7, sy[i] + 3, 2, 2);
            setcolor(BLACK); setfillstyle(SOLID_FILL, BLACK);
            fillellipse(sx[i] + 3, sy[i] + 3, 1, 1);
            fillellipse(sx[i] + 7, sy[i] + 3, 1, 1);
        }
    }
    setfillstyle(SOLID_FILL, DARKGRAY); bar(0, 0, 350, 30);
    setcolor(WHITE);
    char stats[100]; sprintf(stats, "Score: %d  Lvl: %d  Best: %d", currentScore, level, highScore);
    outtextxy(10, 8, stats);
    if (paused) { setcolor(LIGHTRED); outtextxy(280, 8, "PAUSED"); }
    rectangle(0, 30, 350, 354);
}

// Game Over Screen Handler
void handleGameOver() {
    render(); // Draw final state
    setcolor(RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(80, 180, "GAME OVER");
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(85, 220, "Press any key to Menu");
    getch(); // Wait for user
}

// Logic Engine
void gameLogic() {
    if (kbhit()) {
        char k = getch();
        if (k == 0 || k == -32) k = getch();
        if (k == 32) paused = !paused;
        else if ((k == 'w' || k == 72) && lastDir != 's') direction = 'w';
        else if ((k == 's' || k == 80) && lastDir != 'w') direction = 's';
        else if ((k == 'a' || k == 75) && lastDir != 'd') direction = 'a';
        else if ((k == 'd' || k == 77) && lastDir != 'a') direction = 'd';
        else if (k == 27) playing = false;
    }

    if (paused) { render(); return; }

    lastDir = direction;
    if (direction == 'w') y1 -= 10;
    else if (direction == 's') y1 += 10;
    else if (direction == 'a') x1 -= 10;
    else if (direction == 'd') x1 += 10;

    // Boundary Check
    if (x1 < 0 || x1 >= 350 || y1 < 30 || y1 >= 354) { playing = false; handleGameOver(); return; }
    // Self Collision
    for (size_t i = 0; i < sx.size(); i++)
        if (x1 == sx[i] && y1 == sy[i]) { playing = false; handleGameOver(); return; }

    if (playing) {
        sx.insert(sx.begin(), x1);
        sy.insert(sy.begin(), y1);
        if (x1 == fruitX && y1 == fruitY) {
            currentScore += (currentDifficulty == HIGH) ? 15 : 10;
            if (currentScore > 0 && currentScore % 50 == 0) { level++; if (speed > 40) speed -= 20; }
            fruitX = (rand() % 33 + 1) * 10; fruitY = (rand() % 28 + 5) * 10;
        } else { sx.pop_back(); sy.pop_back(); }
        render();
    }
}

int main() {
    handleScore(false);
    initwindow(350, 420, "Snake Premium Plus");
    int sel = 0;
    while (1) {
        cleardevice();
        setbkcolor(BLACK);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        if (inDiffMenu) {
            setcolor(YELLOW); outtextxy(70, 50, "DIFFICULTY");
            const char* d_opts[] = {"LOW", "NORMAL", "HIGH", "BACK"};
            for(int i=0; i<4; i++) { setcolor(sel==i?GREEN:WHITE); outtextxy(100, 120+i*40, (char*)d_opts[i]); }
        } else {
            setcolor(YELLOW); outtextxy(80, 50, "SNAKE GAME");
            const char* m_opts[] = {"START", "DIFFICULTY", "HIGH SCORE", "HELP", "EXIT"};
            for(int i=0; i<5; i++) { setcolor(sel==i?GREEN:WHITE); outtextxy(100, 120+i*40, (char*)m_opts[i]); }
        }
        char k = getch();
        if (k == 0 || k == -32) {
            k = getch(); int limit = inDiffMenu ? 4 : 5;
            if (k == 72) sel = (sel + limit - 1) % limit; else if (k == 80) sel = (sel + 1) % limit;
        } else if (k == 13) {
            if (inDiffMenu) {
                if (sel < 3) currentDifficulty = (sel == 0) ? LOW : (sel == 1 ? NORMAL : HIGH);
                inDiffMenu = false; sel = 1;
            } else {
                if (sel == 0) {
                    resetGame();
                    while (playing) { gameLogic(); delay(speed); }
                    if (currentScore > highScore) { highScore = currentScore; handleScore(true); }
                }
                else if (sel == 1) { inDiffMenu = true; sel = 0; }
                else if (sel == 2) showHighScore();
                else if (sel == 3) showHelp();
                else if (sel == 4) break;
            }
        }
    }
    closegraph(); return 0;
}
