#pragma once

#include "../core/symbolTable.h"

#include <mutex>
#include <raylib.h>
#include <string>
#include <thread>

class CalculatorApp {
  public:
    CalculatorApp();
    ~CalculatorApp();

    void run();

  private:
    SymbolTable symbolTable;

    int width;
    int height;
    std::string title = "Calculator";
    int fps = 60;
    int fontSize = 20;
    std::string saveFileName = "data/history.txt";

    std::string input = "";
    std::string answer = "";
    std::thread t;
    Rectangle ansRect;

    bool calculateFlag = false;
    std::mutex mtx;

  private:
    void inputChecker();
    void update();
    void draw();
};
