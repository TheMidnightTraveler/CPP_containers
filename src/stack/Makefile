CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror
LDFLAGS = -lgtest -lgtest_main -pthread

all: clean test

test: test.cpp s21_stack.h s21_stack.tpp
	$(CXX) $(CXXFLAGS) test.cpp -o test_runner $(LDFLAGS)
	./test_runner

clean:
	rm -f test_runner

.PHONY: all test clean
