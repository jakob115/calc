#include "calculatorApp.h"
#include "../core/calculator.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <raylib.h>
#include <string>
#include <thread>

CalculatorApp::CalculatorApp() {
    width = 600;
    height = 400;
    ansRect.width = (float)width;
    ansRect.height = (float)height / 2.0f;
    ansRect.x = 0.0f;
    ansRect.y = (float)height / 2.0f;

    calculateFlag = false;
}

CalculatorApp::~CalculatorApp() {
    CloseWindow();
    if (t.joinable()) t.join();
}

void CalculatorApp::inputChecker() {
    while (!WindowShouldClose()) {
        int key = GetCharPressed();

        // add key to input
        if (key != 0) {
            input += (char)key;
        }
        // <DEL> to delete last char
        if (IsKeyPressed(KEY_BACKSPACE) && input.size() != 0) {
            input.pop_back();
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        // <ENTER> to calculate equation
        if (IsKeyPressed(KEY_ENTER) && input.size() != 0) {
            calculateFlag = true;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        // copy answer into cliboard
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && mouseX >= ansRect.x &&
            mouseX < ansRect.x + width && mouseY >= ansRect.y &&
            mouseY < ansRect.y + height) {
            if (answer != "")
                SetClipboardText(answer.c_str());
        }
        // paste clipboard into input
        if ((IsKeyPressed(KEY_LEFT_CONTROL) || IsKeyPressed(KEY_RIGHT_CONTROL)) && IsKeyPressed(KEY_V)) {
            std::string clipboard = GetClipboardText();
            input = clipboard;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void CalculatorApp::update() {
    Calculator calc(symbolTable);

    calc.giveEquation(input);
    calc.calculate();
    double ansDouble = calc.getResult();
    if ((int)ansDouble == ansDouble) {
        answer = std::to_string((int)ansDouble);
    } else {
        answer = std::to_string(ansDouble);
    }

    std::ofstream saveFile(saveFileName, std::ios::app);
    if (!saveFile) {
        std::cerr << "Error: Cannot open save file\n";
    } else {
        saveFile << "Equation: " << input << " | Result: " << answer << "\n";
    }
    saveFile.close();

    input = "";
}

void CalculatorApp::draw() {
    // Set text parameters
    int equationWidth = MeasureText(input.c_str(), fontSize);
    int answerWidth = MeasureText(answer.c_str(), fontSize);
    int eX = (width - equationWidth) / 2;
    int eY = (height / 2 - fontSize) / 2;
    int aX = (width - answerWidth) / 2;
    int aY = (height / 2) + (height / 2 - fontSize) / 2;

    // Draw
    BeginDrawing();
    ClearBackground(DARKGRAY);
    DrawRectangleRec(ansRect, BLACK);
    DrawText(input.c_str(), eX, eY, fontSize, WHITE);
    DrawText(answer.c_str(), aX, aY, fontSize, WHITE);
    EndDrawing();
}

void CalculatorApp::run() {
    InitWindow(width, height, title.c_str());
    SetTargetFPS(fps);
    t = std::thread(&CalculatorApp::inputChecker, this);

    while (!WindowShouldClose()) {
        if (calculateFlag) {
            calculateFlag = false;
            update(); // calculates equation and updates answer
        }
        draw();
    }
}
