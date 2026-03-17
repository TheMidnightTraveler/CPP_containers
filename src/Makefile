CXX      = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror
GTEST    = -lgtest -lgtest_main -pthread
LCOV     = lcov

CONTAINERS      = list vector stack queue set map
CONTAINERS_PLUS = array multiset
ALL_DIRS        = $(CONTAINERS) $(CONTAINERS_PLUS)

TEST_BINS = _test_list _test_vector _test_stack _test_queue _test_set _test_map _test_array _test_multiset

ifeq ($(shell uname -s),Darwin)
  OPENER    := open
  GCOVFLAGS := --coverage
  LCOVFLAGS := --ignore-errors format
  GENHTMLFLAGS := --ignore-errors category,category
  LEAK_CMD  := leaks -atExit --
  LEAK_CHECK := | grep -E "LEAK:|0 leaks"
else
  GCOVFLAGS := --coverage
  OPENER    := xdg-open
  LCOVFLAGS := --ignore-errors mismatch
  GENHTMLFLAGS :=
  LEAK_CMD  := valgrind --leak-check=full --error-exitcode=1
  LEAK_CHECK :=
endif

.PHONY: all test clean format leaks gcov_report _build_tests _run_tests _gen_report

all: test

test:
	@echo "=== s21_containers: running all tests ==="
	@$(MAKE) -C list     test
	@$(MAKE) -C vector   test
	@$(MAKE) -C stack    test
	@$(MAKE) -C queue    test
	@$(MAKE) -C set      test
	@$(MAKE) -C map      test
	@echo "=== s21_containersplus: running all tests ==="
	@$(MAKE) -C array    test
	@$(MAKE) -C multiset test
	@echo "=== All tests complete ==="

clean:
	@for dir in $(ALL_DIRS); do $(MAKE) -C $$dir clean; done
	@rm -f $(TEST_BINS) coverage.info
	@rm -rf coverage
	@find . -maxdepth 2 \( -name "*.gcda" -o -name "*.gcno" \) -delete

format:
	@cp ../materials/linters/.clang-format .
	@for dir in $(ALL_DIRS); do \
		clang-format -i $$dir/*.cpp; \
		clang-format -i $$dir/*.h; \
		clang-format -i $$dir/*.tpp; \
	done
	@rm -f .clang-format

leaks: _build_tests
	@echo "=== Leak checks ($(LEAK_CMD)) ==="
	@$(LEAK_CMD) ./_test_list     $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_vector   $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_stack    $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_queue    $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_set      $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_map      $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_array    $(LEAK_CHECK)
	@$(LEAK_CMD) ./_test_multiset $(LEAK_CHECK)
	@$(MAKE) clean

gcov_report: clean _build_tests _run_tests _gen_report

_build_tests:
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./list list/test_list.cpp $(GTEST) $(GCOVFLAGS) -o _test_list
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./vector vector/test_vector.cpp $(GTEST) $(GCOVFLAGS) -o _test_vector
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./stack stack/test.cpp $(GTEST) $(GCOVFLAGS) -o _test_stack
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./queue queue/test.cpp $(GTEST) $(GCOVFLAGS) -o _test_queue
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./set -I./map set/test_set.cpp $(GTEST) $(GCOVFLAGS) -o _test_set
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./map map/test_map.cpp $(GTEST) $(GCOVFLAGS) -o _test_map
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./array array/test_array.cpp $(GTEST) $(GCOVFLAGS) -o _test_array
	$(CXX) $(CXXFLAGS) $(GCOVFLAGS) -I./multiset -I./map multiset/test_multiset.cpp $(GTEST) $(GCOVFLAGS) -o _test_multiset

_run_tests:
	-./_test_list
	-./_test_vector
	-./_test_stack
	-./_test_queue
	-./_test_set
	-./_test_map
	-./_test_array
	-./_test_multiset

_gen_report:
	$(LCOV) --capture --directory . --output-file coverage.info --no-external $(LCOVFLAGS)
	genhtml coverage.info --output-directory coverage $(GENHTMLFLAGS)
	rm -f $(TEST_BINS) coverage.info
	find . -maxdepth 2 \( -name "*.gcda" -o -name "*.gcno" \) -delete
	$(OPENER) coverage/index.html
