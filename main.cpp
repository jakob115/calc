#include <chrono>
#include <iostream>
#include <raylib.h>
#include <thread>

#include "process.h"

using namespace std;

string equation = "";
string answer = " ";
bool calculateFlag = false;

void inputChecker() {
    while (!WindowShouldClose()) {

        int key = GetCharPressed();
        if (key != 0) {
            equation += (char)key;
        }
        if (IsKeyPressed(KEY_BACKSPACE) && equation.size() != 0) {
            equation.pop_back();
        }
        if (IsKeyPressed(KEY_ENTER) && equation.size() != 0) {
            calculateFlag = true;
        }
        // add copy and paste mechanics
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

int main() {

    int width = 600;
    int height = 400;
    InitWindow(width, height, "Calculator");
    SetTargetFPS(60);

    int fontSize = 20;

    thread t(inputChecker);

    // Answer rectangle
    Rectangle ansRect;
    ansRect.width = (float)width;
    ansRect.height = (float)height / 2.0f;
    ansRect.x = 0.0f;
    ansRect.y = (float)height / 2.0f;

    while (!WindowShouldClose()) {

        if (calculateFlag) {
            calculateFlag = false;
            answer = calculate(equation);
            // saveData(equation, answer);
        }

        // Set text parameters
        int equationWidth = MeasureText(equation.c_str(), fontSize);
        int answerWidth = MeasureText(answer.c_str(), fontSize);
        int eX = (width - equationWidth) / 2;
        int eY = (height / 2 - fontSize) / 2;
        int aX = (width - answerWidth) / 2;
        int aY = (height / 2) + (height / 2 - fontSize) / 2;

        // Draw
        BeginDrawing();
        ClearBackground(DARKGRAY);
        DrawRectangleRec(ansRect, BLACK);
        DrawText(equation.c_str(), eX, eY, fontSize, WHITE);
        DrawText(answer.c_str(), aX, aY, fontSize, WHITE);
        EndDrawing();
    }

    CloseWindow();

    t.join();

    return 0;
}
