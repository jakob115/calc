#pragma once

#include <mutex>
#include <raylib.h>
#include <string>
#include <thread>

class CalculatorApp {
  public:
    void run();

  private:

    std::string saveFileName = "calc_history.txt";

    std::string input = "";
    std::string answer = "";


    // Functions
    void cli_newline() const;
    void displayAnswer() const;

    void solve();
};
