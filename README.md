# Chess coordinate lesson

A C program that introduces chessboard coordinates in a staged terminal animation:

1. Letters a–h appear across a row while the explanation types out below it.
2. Numbers 8–1 appear down a column, followed by their typed explanation.
3. An empty 8×8 board appears square by square, followed by the explanation of
   its 64 squares.

Each section is separated by a blank line and kept in the terminal scrollback.

## Build and run

You need a C11 compiler, a POSIX system, and `make`.

```sh
make
./chess
```

Use an ANSI-compatible terminal for the animation. When you redirect output,
all sections print immediately as plain text. On a terminal too small for the
first animated block, the letters appear before their explanation.

```sh
./chess > lesson.txt
make test
make clean
```

`lesson.c` contains the presentation and timing constants: 25 ms per text
character, 125 ms per coordinate, and 40 ms per board square. `make test` checks
board initialization, rendering, and the 64 field-by-field callbacks, then runs
the lesson with redirected output.

## Board representation

`board.h` defines the board and piece types; `board.c` initializes and prints
it. Use `board_print_stepwise` with a callback to pause after each square.
In `board.squares[rank][file]`, rank 0 is 1 and file 0 is a:

```c
board.squares[0][0] = PIECE_WHITE_ROOK; /* a1 */
board.squares[7][7] = PIECE_BLACK_ROOK; /* h8 */
```

In the output, `#` marks an empty dark square. Piece letters are uppercase for
white and lowercase for black: P (pawn), N (knight), B (bishop), R (rook),
Q (queen), and K (king).
