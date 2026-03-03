CC = g++
CFLAGS = -std=c++20 -Wall -Werror -Wextra
TEST_FLAGS = -lgtest -lgtest_main -pthread
LDFLAGS =
LCOV = lcov

TEST_SRC = test_list.cpp
TEST_BIN = test_list

ifeq ($(shell uname -s),Darwin)
  OPENER := open
  GCOVFLAGS := --coverage
  LCOV += --ignore-errors format
else
  GCOVFLAGS := -fprofile-arcs -ftest-coverage
  LDFLAGS := -lgcov
  OPENER := xdg-open
  LCOV += --ignore-errors mismatch
endif

all: test

test: $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) $(TEST_FLAGS) $(LDFLAGS) -o $(TEST_BIN)
	./$(TEST_BIN)
	rm -f $(TEST_BIN)

clean:
	rm -f $(TEST_BIN)
	rm -f *.gcda *.gcno coverage.info
	rm -rf coverage

format:
	cp ../../materials/linters/.clang-format ./
	clang-format -n ./*.cpp ./*.h ./*.tpp
	clang-format -i ./*.cpp ./*.h ./*.tpp
	rm -f .clang-format

gcov_report: CFLAGS += $(GCOVFLAGS)
gcov_report: LDFLAGS += $(GCOVFLAGS)
gcov_report: clean test
	$(LCOV) --capture --directory . --output-file coverage.info --no-external
	genhtml coverage.info --output-directory coverage
	rm -f *.gcda *.gcno coverage.info $(TEST_BIN)
	$(OPENER) coverage/index.html

.PHONY: all test clean format gcov_report
