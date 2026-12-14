CXX=g++
CXXFLAGS=-std=c++17 -O2 -Wall -Wextra -Isrc
HDRS=$(wildcard src/*.hpp)

all: test demo
test: tests/tests.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) tests/tests.cpp -o run_tests
	./run_tests
demo: src/demo.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) src/demo.cpp -o run_demo
	./run_demo
clean:
	rm -f run_tests run_demo
.PHONY: all test demo clean
