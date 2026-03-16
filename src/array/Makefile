CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c++20
TFLAGS = -lgtest -lstdc++ -lm
OBJECT =
SOURCE = *.cpp
BINARY = test.out

all: clang test leaks clean

$(BINARY):
	$(CC) $(CFLAGS) $(SOURCE) $(TFLAGS) -o $(BINARY)

clang:
	clang-format -style=Google -n *.*

test: $(BINARY)
	-./$(BINARY)

leaks: $(BINARY)
	-valgrind --leak-check=full ./$(BINARY) > /dev/null

clean:
	rm -rf $(BINARY)
