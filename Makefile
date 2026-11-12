CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic

.PHONY: all clean test

all: chess

chess: main.o board.o lesson.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

test_board: test_board.o board.o
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^ $(LDLIBS)

main.o board.o lesson.o test_board.o: board.h
main.o lesson.o: lesson.h

test: chess test_board
	./test_board
	./chess > /dev/null

clean:
	$(RM) chess test_board main.o board.o lesson.o test_board.o
