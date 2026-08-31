CXX = g++ 
CXXFLAGS = -std=c++20 -Wall -g -O0 

LIBRARY_CLI = -lm -ldl -lX11 
LIBRARY_GUI = -lraylib -lm -lpthread -ldl -lX11 

CALC_SRC = src/core/calculator.cpp \
		   src/core/lexer.cpp \
		   src/core/parser.cpp \
		   src/core/evaluate.cpp \
		   src/core/utils.cpp

SRC_CLI = src/cli/main.cpp \
	  src/cli/cliApp.cpp \
	  $(CALC_SRC)

SRC_GUI = src/gui/main.cpp \
	  src/gui/guiApp.cpp \
	  $(CALC_SRC)

OUT_CLI = bin/app_cli 
OUT_GUI = bin/app_gui

all: cli gui

cli:
	$(CXX) $(CXXFLAGS) $(SRC_CLI) -o $(OUT_CLI) $(LIBRARY_CLI) 
	
gui:
	$(CXX) $(CXXFLAGS) $(SRC_GUI) -o $(OUT_GUI) $(LIBRARY_GUI) 

clean: 
	rm -f $(OUT_CLI) $(OUT_GUI) 

run-cli: $(OUT_CLI) 
	./$(OUT_CLI)

run-gui: $(OUT_GUI)
	./$(OUT_GUI)
