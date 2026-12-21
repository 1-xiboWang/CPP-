CXX = g++
CXXFLAGS = -g -Wall -Wextra -std=c++17
all: hello.exe debug.exe 2_1.exe
%.exe: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@
stages: hello.cpp
	gcc -E hello.cpp -o hello.ii
	gcc -S hello.cpp -o hello.s
	gcc -c hello.cpp -o hello.o
	g++ hello.o -o hello.exe
