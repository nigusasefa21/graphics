#include <graphics.h>
#include <iostream>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <cstdio>
#include <windows.h>
using namespace std;

int main()
{
    // Initialize graphics
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    srand(time(NULL));

    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    // Paddles
    int paddle1X = 30;
    int paddle1Y = screenHeight / 2 - 60;
    int paddle2X = screenWidth - 45;
    int paddle2Y = screenHeight / 2 - 60;
    int paddleWidth = 15;
    int paddleHeight = 100;
    int paddle1Speed = 6;
    int paddle2Speed = 5;

    // Ball
    int ballX = screenWidth / 2;
    int ballY = screenHeight / 2;
    int ballRadius = 8;
    float ballSpeedX = 4.0f;
    float ballSpeedY = 3.0f;

    int hitCount = 0;
    int score1 = 0, score2 = 0;
    bool isPlayer2AI = true;

    // Game loop - SIMPLE, NO COMPLEX CONDITIONS
    while(score1 < 3 && score2 < 3)
    {
        // INPUT
        if(kbhit())
        {
            char key = getch();
            if(key == 27) break;
            if(key == 'w' && paddle1Y > 0) paddle1Y -= paddle1Speed;
            if(key == 's' && paddle1Y < screenHeight - paddleHeight) paddle1Y += paddle1Speed;
            if(!isPlayer2AI)
            {
                if(key == 72 && paddle2Y > 0) paddle2Y -= 5;
                if(key == 80 && paddle2Y < screenHeight - paddleHeight) paddle2Y += 5;
            }
            if(key == 'm') isPlayer2AI = !isPlayer2AI;
        }

        // AI
        if(isPlayer2AI)
        {
            if(ballY < paddle2Y + paddleHeight/2 && paddle2Y > 0) paddle2Y -= paddle2Speed;
            if(ballY > paddle2Y + paddleHeight/2 && paddle2Y < screenHeight - paddleHeight) paddle2Y += paddle2Speed;
        }

        // Ball movement
        ballX += (int)ballSpeedX;
        ballY += (int)ballSpeedY;

        // Wall collision
        if(ballY - ballRadius <= 0)
        {
            ballY = ballRadius;
            ballSpeedY = -ballSpeedY;
            Beep(400, 30);
        }
        if(ballY + ballRadius >= screenHeight)
        {
            ballY = screenHeight - ballRadius;
            ballSpeedY = -ballSpeedY;
            Beep(400, 30);
        }

        // Paddle 1 collision
        if(ballX - ballRadius <= paddle1X + paddleWidth &&
           ballX + ballRadius >= paddle1X &&
           ballY + ballRadius >= paddle1Y &&
           ballY - ballRadius <= paddle1Y + paddleHeight)
        {
            ballX = paddle1X + paddleWidth + ballRadius;
            ballSpeedX = -ballSpeedX;
            Beep(800, 40);
            hitCount++;
            if(ballSpeedX > 0) ballSpeedX += 0.3f;
            else ballSpeedX -= 0.3f;
            if(ballSpeedX > 10) ballSpeedX = 10;
            if(ballSpeedX < -10) ballSpeedX = -10;
        }

        // Paddle 2 collision
        if(ballX + ballRadius >= paddle2X &&
           ballX - ballRadius <= paddle2X + paddleWidth &&
           ballY + ballRadius >= paddle2Y &&
           ballY - ballRadius <= paddle2Y + paddleHeight)
        {
            ballX = paddle2X - ballRadius;
            ballSpeedX = -ballSpeedX;
            Beep(800, 40);
            hitCount++;
            if(ballSpeedX > 0) ballSpeedX += 0.3f;
            else ballSpeedX -= 0.3f;
            if(ballSpeedX > 10) ballSpeedX = 10;
            if(ballSpeedX < -10) ballSpeedX = -10;
        }

        // Scoring
        if(ballX + ballRadius >= screenWidth)
        {
            score1++;
            Beep(1200, 100);
            ballX = screenWidth/2;
            ballY = screenHeight/2;
            ballSpeedX = 4;
            ballSpeedY = 3;
            hitCount = 0;
            delay(400);
        }

        if(ballX - ballRadius <= 0)
        {
            score2++;
            Beep(1200, 100);
            ballX = screenWidth/2;
            ballY = screenHeight/2;
            ballSpeedX = -4;
            ballSpeedY = 3;
            hitCount = 0;
            delay(400);
        }

        // DRAW EVERYTHING
        cleardevice();

        // Borders
        setcolor(WHITE);
        rectangle(1, 1, screenWidth-1, screenHeight-1);

        // Center line
        for(int i = 0; i < screenHeight; i += 20)
            line(screenWidth/2, i, screenWidth/2, i+10);

        // Paddles
        setfillstyle(SOLID_FILL, WHITE);
        bar(paddle1X, paddle1Y, paddle1X+paddleWidth, paddle1Y+paddleHeight);
        bar(paddle2X, paddle2Y, paddle2X+paddleWidth, paddle2Y+paddleHeight);

        // Ball
        fillellipse(ballX, ballY, ballRadius, ballRadius);

        // Scores
        char txt[30];
        sprintf(txt, "%d    %d", score1, score2);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
        outtextxy(screenWidth/2-50, 20, txt);

        // Target
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        setcolor(YELLOW);
        outtextxy(screenWidth/2-60, 70, (char*)"FIRST TO 3 POINTS");

        // Info
        sprintf(txt, "HITS: %d  SPEED: %.0f", hitCount, abs(ballSpeedX));
        setcolor(CYAN);
        outtextxy(screenWidth/2-80, screenHeight-50, txt);

        // Controls
        setcolor(LIGHTGRAY);
        outtextxy(10, screenHeight-30, (char*)"W/S");
        outtextxy(screenWidth-80, screenHeight-30, (char*)"ESC");
        outtextxy(screenWidth-130, screenHeight-50, isPlayer2AI ? (char*)"AI" : (char*)"2P");

        delay(16);
    }

    // ========== GAME OVER (CLOSE AND REOPEN GRAPHICS TO PREVENT STACK) ==========
    closegraph();

    // Re-initialize for game over screen
    initgraph(&gd, &gm, "");

    cleardevice();

    // Game over sound
    Beep(300, 200);
    Beep(200, 200);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setcolor(RED);
    outtextxy(screenWidth/2-70, screenHeight/2-40, (char*)"GAME OVER");

    char final[50];
    sprintf(final, "SCORE: %d - %d", score1, score2);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    outtextxy(screenWidth/2-90, screenHeight/2, final);

    if(score1 >= 3)
    {
        setcolor(GREEN);
        outtextxy(screenWidth/2-80, screenHeight/2+40, (char*)"PLAYER 1 WINS");
        Beep(1000, 300);
        Beep(1200, 300);
    }
    else if(score2 >= 3)
    {
        setcolor(GREEN);
        outtextxy(screenWidth/2-80, screenHeight/2+40, (char*)"PLAYER 2 WINS");
        Beep(1000, 300);
        Beep(1200, 300);
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGRAY);
    outtextxy(screenWidth/2-80, screenHeight/2+80, (char*)"Press any key");

    getch();
    closegraph();

    return 0;
}
