CXX=g++
CXXFLAGS=-std=c++17 -O2 -Wall -Wextra -pthread
all: client
client: client.cpp net.cpp net.h
	$(CXX) $(CXXFLAGS) client.cpp net.cpp -o client
clean:
	rm -f client *.o
.PHONY: all clean
