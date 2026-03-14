CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++20
LDFLAGS = -lgtest -lgtest_main -pthread

.PHONY: all test clean

all: test

test: test.cpp
	$(CXX) $(CXXFLAGS) test.cpp -o test_runner $(LDFLAGS)
	./test_runner

clean:
	rm -f test_runner
