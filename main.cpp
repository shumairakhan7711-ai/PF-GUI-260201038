#include "raylib.h"
#include <string>
using namespace std;

double calculate(double a, double b, char op)
{
    switch (op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }
    return b;
}

string formatNumber(double n)
{
    string s = to_string(n);
    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
    if (s == "-0") s = "0";
    return s;
}

int main()
{
    InitWindow(400, 600, "Calculator");
    SetTargetFPS(60);

    string labels[5][4] = {
        {"C",   "<", "%", "/"},
        {"7",   "8", "9", "*"},
        {"4",   "5", "6", "-"},
        {"1",   "2", "3", "+"},
        {"+/-", "0", ".", "="}
    };

    string display = "0";
    double firstNum = 0;
    char op = ' ';
    bool startNew = false;

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        // ---------- handle clicks ----------
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            for (int r = 0; r < 5; r++)
            {
                for (int c = 0; c < 4; c++)
                {
                    Rectangle box = {20.0f + c * 92, 150.0f + r * 88, 84, 80};

                    if (CheckCollisionPointRec(mouse, box))
                    {
                        string b = labels[r][c];
                        char ch = b[0];

                        if (display == "Error" && b != "C")
                        {
                            // ignore everything until C is pressed
                        }
                        else if (b == "C")
                        {
                            display = "0";
                            firstNum = 0;
                            op = ' ';
                            startNew = false;
                        }
                        else if (b == "<")
                        {
                            if (!startNew)
                            {
                                if (display.length() <= 1 || (display.length() == 2 && display[0] == '-'))
                                    display = "0";
                                else
                                    display.pop_back();
                            }
                        }
                        else if (b == "+/-")
                        {
                            if (display != "0")
                            {
                                if (display[0] == '-') display.erase(0, 1);
                                else display = "-" + display;
                            }
                        }
                        else if (b == "%")
                        {
                            display = formatNumber(stod(display) / 100);
                            startNew = true;
                        }
                        else if (b == ".")
                        {
                            if (startNew)
                            {
                                display = "0.";
                                startNew = false;
                            }
                            else if (display.find('.') == string::npos)
                            {
                                display += ".";
                            }
                        }
                        else if (b.length() == 1 && ch >= '0' && ch <= '9')
                        {
                            if (startNew || display == "0")
                            {
                                display = b;
                                startNew = false;
                            }
                            else if (display.length() < 12)
                            {
                                display += b;
                            }
                        }
                        else if (b == "+" || b == "-" || b == "*" || b == "/")
                        {
                            if (op != ' ' && !startNew)
                            {
                                double second = stod(display);
                                if (op == '/' && second == 0)
                                {
                                    display = "Error";
                                    op = ' ';
                                }
                                else
                                {
                                    firstNum = calculate(firstNum, second, op);
                                    display = formatNumber(firstNum);
                                }
                            }
                            else
                            {
                                firstNum = stod(display);
                            }

                            if (display != "Error")
                            {
                                op = ch;
                                startNew = true;
                            }
                        }
                        else if (b == "=")
                        {
                            if (op != ' ')
                            {
                                double second = stod(display);
                                if (op == '/' && second == 0)
                                    display = "Error";
                                else
                                    display = formatNumber(calculate(firstNum, second, op));
                                op = ' ';
                                startNew = true;
                            }
                        }
                    }
                }
            }
        }

        // ---------- draw ----------
        BeginDrawing();
        ClearBackground(Color{30, 30, 40, 255});

        // display screen
        DrawRectangleRounded(Rectangle{20, 20, 360, 110}, 0.15f, 8, Color{15, 15, 22, 255});
        int fontSize = 48;
        while (MeasureText(display.c_str(), fontSize) > 330) fontSize -= 2;
        int textW = MeasureText(display.c_str(), fontSize);
        DrawText(display.c_str(), 370 - textW, 120 - fontSize, fontSize, WHITE);

        // buttons
        for (int r = 0; r < 5; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                Rectangle box = {20.0f + c * 92, 150.0f + r * 88, 84, 80};

                Color color;
                if (c == 3) color = Color{255, 149, 0, 255};
                else if (r == 0) color = Color{90, 90, 105, 255};
                else color = Color{55, 55, 70, 255};

                if (CheckCollisionPointRec(mouse, box))
                    color = ColorBrightness(color, 0.25f);

                DrawRectangleRounded(box, 0.3f, 8, color);

                int tw = MeasureText(labels[r][c].c_str(), 30);
                DrawText(labels[r][c].c_str(), (int)(box.x + (84 - tw) / 2), (int)(box.y + 25), 30, WHITE);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}