#pragma once

#include <mutex>
#include <raylib.h>
#include <string>
#include <thread>

class CalculatorApp {
  public:
    void run();

  private:
    enum inputType {
        inputType_exit,
        inputType_save,
        inputType_var,
    
        inputType_equation
    };

    std::string saveFileName = "calc_history.txt";

    std::string input = "";
    std::string answer = "";


    // Functions
    void cli_newline() const;
    int processInput();
    inputType determineType() const;
    
    void save();
    void solve();
    void displayAnswer() const;
    void saveVar();
};
