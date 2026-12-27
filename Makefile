CXX = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra

all: tp1

tp1: tp1.cpp
	$(CXX) $(CXXFLAGS) tp1.cpp -o tp1

clean:
	rm -f tp1 tp1.exe
