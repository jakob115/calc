CXX = g++ 
CXXFLAGS = -std=c++20 -Wall -g -O0 

INCLUDES_CLI = -Iinclude -Isrc/cli -Isrc/calculator
INCLUDES_GUI = -Iinclude -Isrc/gui -Isrc/calculator

LIBRARY_CLI = -lm -ldl -lX11 
LIBRARY_GUI = -lraylib -lm -lpthread -ldl -lX11 

CALC_SRC = src/calculator/calculator.cpp \
		   src/calculator/lexer.cpp \
		   src/calculator/parser.cpp \
		   src/calculator/evaluate.cpp

SRC_CLI = src/cli/main.cpp \
	  src/cli/calculatorApp.cpp \
	  $(CALC_SRC)

SRC_GUI = src/gui/main.cpp \
	  src/gui/calculatorApp.cpp \
	  $(CALC_SRC)

OUT_CLI = bin/app_cli 
OUT_GUI = bin/app_gui

cli:
	$(CXX) $(CXXFLAGS) $(SRC_CLI) -o $(OUT_CLI) $(LIBRARY_CLI) $(INCLUDES_CLI) 
gui:
	$(CXX) $(CXXFLAGS) $(SRC_GUI) -o $(OUT_GUI) $(LIBRARY_GUI) $(INCLUDES_GUI) 
clean: 
	rm -f $(OUT_CLI) $(OUT_GUI) 
run-cli: $(OUT_CLI) 
	./$(OUT_CLI)
run-gui: $(OUT_GUI)
	./$(OUT_GUI)
