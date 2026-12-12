CXX = g++
CXXFLAGS=-std=c++17 -O2 -Wall -Wextra -pthread
all: tracker
tracker: tracker.cpp net.cpp net.h
	$(CXX) $(CXXFLAGS) tracker.cpp net.cpp -o tracker
clean:
	rm -f tracker *.o
.PHONY: all clean
