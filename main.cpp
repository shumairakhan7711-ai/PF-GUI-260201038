#include "raylib.h"
#include <string>
#include <cstdlib>
using namespace std;

int main()
{
    InitWindow(400, 500, "Calculator");
    SetTargetFPS(60);

    string labels[16] = {"7", "8", "9", "/",
                         "4", "5", "6", "*",
                         "1", "2", "3", "-",
                         "C", "0", "=", "+"};

    string display = "0";
    double first = 0;
    char op = ' ';
    bool newNumber = true;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKBLUE);

        // screen
        DrawRectangle(20, 20, 360, 80, BLACK);
        DrawText(display.c_str(), 30, 40, 40, WHITE);

        // buttons
        for (int i = 0; i < 16; i++)
        {
            float x = 20 + (i % 4) * 92;
            float y = 120 + (i / 4) * 92;
            Rectangle box = {x, y, 84, 84};

            Color color = SKYBLUE;                  // numbers
            if (i % 4 == 3) color = ORANGE;         // + - * /
            if (labels[i] == "C") color = RED;
            if (labels[i] == "=") color = GREEN;

            DrawRectangleRec(box, color);
            DrawText(labels[i].c_str(), x + 32, y + 26, 30, WHITE);

            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
                CheckCollisionPointRec(GetMousePosition(), box))
            {
                string b = labels[i];

                if (b == "C")
                {
                    display = "0";
                    first = 0;
                    op = ' ';
                    newNumber = true;
                }
                else if (b >= "0" && b <= "9")
                {
                    if (newNumber)
                        display = b;
                    else if (display.length() < 12)
                        display += b;
                    newNumber = false;
                }
                else   // + - * / =
                {
                    if (op != ' ' && !newNumber)
                    {
                        double second = atof(display.c_str());

                        if (op == '+') first = first + second;
                        if (op == '-') first = first - second;
                        if (op == '*') first = first * second;
                        if (op == '/') first = first / second;

                        if (op == '/' && second == 0)
                            display = "Error";
                        else
                            display = TextFormat("%.10g", first);
                    }

                    if (display == "Error")
                    {
                        op = ' ';
                    }
                    else
                    {
                        first = atof(display.c_str());
                        if (b == "=")
                            op = ' ';
                        else
                            op = b[0];
                    }
                    newNumber = true;
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
