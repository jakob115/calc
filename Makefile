CXX = g++ 
CXXFLAGS = -std=c++20 -Wall -g -O0 

INCLUDES = -Iinclude -Isrc/app -Isrc/calculator
LIBRARY = -lraylib -lm -lpthread -ldl -lX11 

SRC = src/main.cpp \
	  src/app/calculatorApp.cpp \
	  src/calculator/calculator.cpp \
	  src/calculator/lexer.cpp \
	  src/calculator/parser.cpp \
	  src/calculator/evaluate.cpp

OUT = bin/app 

all: 
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBRARY) $(INCLUDES) 
clean: 
	rm -f $(OUT) 
run: $(OUT) 
	./$(OUT)
