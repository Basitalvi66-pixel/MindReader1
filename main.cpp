#include "raylib.h"

#define MAX 2000
#define CELL 50
#define AUTHOR "Your Name"      // <-- type your name here

int history[MAX];       // every move so far: 0 up, 1 down, 2 left, 3 right
int moves = 0;

// Look for earlier times you made the same last k moves, and count what came next.
// Longer patterns are tried first. Returns the guess and fills the probabilities.
int Predict(float chance[4], int* used)
{
    for (int k = 4; k >= 0; k--)
    {
        int count[4] = { 0 }, total = 0;
        for (int i = k; i < moves; i++)
        {
            bool same = true;
            for (int j = 1; j <= k; j++)
                if (history[i - j] != history[moves - j]) same = false;
            if (same) { count[history[i]]++; total++; }
        }
        if (total >= 2 || k == 0)
        {
            int best = GetRandomValue(0, 3);
            for (int d = 0; d < 4; d++)
            {
                chance[d] = total ? (float)count[d] / total : 0.25f;
                if (count[d] > count[best]) best = d;
            }
            *used = k;
            return best;
        }
    }
    return 0;
}

int main(void)
{
    InitWindow(800, 500, "Mind Reader");
    SetTargetFPS(60);

    int keys[4] = { KEY_W, KEY_S, KEY_A, KEY_D };
    int dx[4] = { 0, 0, -1, 1 }, dy[4] = { -1, 1, 0, 0 };
    const char* name[4] = { "UP", "DOWN", "LEFT", "RIGHT" };

    int x = 5, y = 5, coinX = 2, coinY = 2, trapX = -1, trapY = -1;
    int lives = 10, coins = 0, correct = 0, used = 0;
    bool peek = false, started = false;
    float chance[4];
    int guess = Predict(chance, &used);     // decided BEFORE you press a key

    while (!WindowShouldClose())
    {
        if (!started)       // start screen
        {
            if (IsKeyPressed(KEY_ENTER)) started = true;

            BeginDrawing();
            ClearBackground((Color) { 20, 20, 30, 255 });
            DrawText("MIND READER", 190, 60, 60, SKYBLUE);
            DrawText(TextFormat("by %s", AUTHOR), 190, 130, 20, GRAY);
            DrawText("Can you be unpredictable?", 190, 190, 30, WHITE);
            DrawText("- Move with W A S D", 190, 250, 20, WHITE);
            DrawText("- The computer guesses your move before you make it", 190, 280, 20, WHITE);
            DrawText("- Each correct guess costs you a life", 190, 310, 20, WHITE);
            DrawText("- Collect coins and press V to peek into its mind", 190, 340, 20, WHITE);
            DrawText("Press ENTER to start", 190, 410, 30, GOLD);
            EndDrawing();
            continue;
        }

        if (IsKeyPressed(KEY_V)) peek = !peek;
        if (IsKeyPressed(KEY_R))
        {
            moves = coins = correct = 0;
            lives = 10;
            trapX = trapY = -1;
            guess = Predict(chance, &used);
        }

        for (int d = 0; d < 4; d++)
        {
            if (!IsKeyPressed(keys[d]) || lives <= 0 || moves >= MAX) continue;

            // the trap goes where the computer thought you would go
            trapX = (x + dx[guess] + 10) % 10;
            trapY = (y + dy[guess] + 10) % 10;
            x = (x + dx[d] + 10) % 10;          // the edges wrap around
            y = (y + dy[d] + 10) % 10;

            if (d == guess) { correct++; lives--; }
            if (x == coinX && y == coinY)
            {
                coins++;
                coinX = GetRandomValue(0, 9);
                coinY = GetRandomValue(0, 9);
            }
            history[moves++] = d;               // learn from this move
            guess = Predict(chance, &used);
        }

        BeginDrawing();
        ClearBackground((Color) { 20, 20, 30, 255 });
        for (int i = 0; i < 10; i++)
            for (int j = 0; j < 10; j++) DrawRectangleLines(i * CELL, j * CELL, CELL, CELL, DARKGRAY);
        if (trapX >= 0) DrawRectangle(trapX * CELL + 5, trapY * CELL + 5, 40, 40, Fade(RED, 0.6f));
        DrawCircle(coinX * CELL + 25, coinY * CELL + 25, 10, GOLD);
        DrawCircle(x * CELL + 25, y * CELL + 25, 18, SKYBLUE);

        float accuracy = moves ? 100.0f * correct / moves : 0;
        DrawText(TextFormat("Lives: %d   Coins: %d", lives, coins), 520, 20, 20, WHITE);
        DrawText(TextFormat("Moves: %d", moves), 520, 60, 20, WHITE);
        DrawText(TextFormat("Read your mind: %.0f%%", accuracy), 520, 90, 20, accuracy > 25 ? RED : LIME);
        DrawText("Pure chance is 25%", 520, 115, 20, GRAY);
        DrawText("WASD move, R restart", 520, 160, 20, GRAY);
        DrawText("V: peek into its mind", 520, 185, 20, GRAY);
        if (peek)
        {
            DrawText(TextFormat("Pattern length: %d", used), 520, 230, 20, WHITE);
            for (int d = 0; d < 4; d++)
            {
                DrawText(name[d], 520, 265 + d * 30, 20, d == guess ? RED : WHITE);
                DrawRectangle(600, 265 + d * 30, chance[d] * 180, 20, d == guess ? RED : GRAY);
            }
        }
        if (lives <= 0) DrawText("IT KNOWS YOU. Press R", 90, 230, 30, WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
