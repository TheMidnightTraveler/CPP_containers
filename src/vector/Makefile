CC = g++
CFLAGS = -std=c++20 -Wall -Werror -Wextra
TEST_FLAGS = -lgtest -lgtest_main -pthread
LDFLAGS =
LCOV = lcov

TEST_SRC = test_vector.cpp
TEST_BIN = test_vector
TMP_BINS = test_vector_asan _dbg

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
	rm -f $(TEST_BIN) $(TMP_BINS) *.gcda *.gcno *.gcov
	rm -rf *.dSYM

clean:
	rm -f $(TEST_BIN) $(TMP_BINS)
	rm -f *.gcda *.gcno *.gcov *.out coverage.info
	rm -f .DS_Store
	rm -rf coverage
	rm -rf *.dSYM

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
	rm -f *.gcda *.gcno *.gcov coverage.info $(TEST_BIN) $(TMP_BINS)
	rm -rf *.dSYM
	$(OPENER) coverage/index.html

.PHONY: all test clean format gcov_report