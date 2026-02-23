CXX = g++ 
CXXFLAGS = -std=c++20 -Wall 

INCLUDES = -I/usr/include/raylib 
LIBRARY = -lraylib -lm -lpthread -ldl -lX11 

SRC = main.cpp process.cpp 
OUT = app 

all: 
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBRARY) $(INCLUDES) 
clean: 
	rm -f $(OUT) 
run: $(OUT) 
	./$(OUT)
