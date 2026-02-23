#pragma once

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
    int width = 600;
    int height = 400;
    std::string title = "Calculator";
    int fps = 60;
    int fontSize = 20;
    std::string saveFileName = "history.txt";

    std::string input;
    std::string answer;
    std::thread t;
    Rectangle ansRect;

    bool calculateFlag;
    std::mutex mtx;

  private:
    void inputChecker();
    void update();
    void draw();
};
