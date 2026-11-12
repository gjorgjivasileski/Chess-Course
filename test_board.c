#include "board.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(condition)                                                      \
    do {                                                                      \
        if (!(condition)) {                                                   \
            fprintf(stderr, "Check failed at %s:%d: %s\n",                    \
                    __FILE__, __LINE__, #condition);                          \
            return EXIT_FAILURE;                                              \
        }                                                                     \
    } while (0)

typedef struct {
    FILE *stream;
    size_t count;
    long position;
    bool progressive;
} FieldProgress;

static void record_field(void *context)
{
    FieldProgress *progress = context;
    long position = ftell(progress->stream);

    if (position <= progress->position) {
        progress->progressive = false;
    }
    progress->position = position;
    ++progress->count;
}

int main(void)
{
    static const char expected[] =
        "    a   b   c   d   e   f   g   h\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "8 | k | # |   | # |   | # |   | r | 8\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "7 | # |   | # |   | # |   | # |   | 7\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "6 |   | # |   | # |   | # |   | # | 6\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "5 | # |   | # |   | # |   | # |   | 5\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "4 |   | # |   | # |   | # |   | # | 4\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "3 | # |   | # |   | # |   | # |   | 3\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "2 |   | # |   | # |   | # |   | # | 2\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "1 | R |   | # |   | # |   | # | K | 1\n"
        "  +---+---+---+---+---+---+---+---+\n"
        "    a   b   c   d   e   f   g   h\n";
    Board board;
    FILE *output;
    FILE *baseline;
    int actual_character;
    int expected_character;
    char actual[sizeof expected];
    size_t length;

    board_init(&board);
    for (int rank = 0; rank < BOARD_SIZE; ++rank) {
        for (int file = 0; file < BOARD_SIZE; ++file) {
            CHECK(board.squares[rank][file] == PIECE_EMPTY);
        }
    }

    /* Check the empty-board fixture independently of the lesson presentation. */
    output = tmpfile();
    CHECK(output != NULL);
    baseline = fopen("expected_board.txt", "r");
    CHECK(baseline != NULL);
    board_print(&board, output);
    CHECK(fseek(output, 0, SEEK_SET) == 0);
    do {
        actual_character = fgetc(output);
        expected_character = fgetc(baseline);
        CHECK(actual_character == expected_character);
    } while (expected_character != EOF);
    CHECK(!ferror(output));
    CHECK(!ferror(baseline));
    CHECK(fclose(output) == 0);
    CHECK(fclose(baseline) == 0);

    board.squares[0][0] = PIECE_WHITE_ROOK;
    board.squares[0][7] = PIECE_WHITE_KING;
    board.squares[7][0] = PIECE_BLACK_KING;
    board.squares[7][7] = PIECE_BLACK_ROOK;

    output = tmpfile();
    CHECK(output != NULL);
    FieldProgress progress = {output, 0, 0, true};
    board_print_stepwise(&board, output, record_field, &progress);
    CHECK(progress.count == BOARD_SIZE * BOARD_SIZE);
    CHECK(progress.progressive);
    CHECK(fseek(output, 0, SEEK_SET) == 0);
    length = fread(actual, 1, sizeof actual - 1, output);
    actual[length] = '\0';
    CHECK(!ferror(output));
    CHECK(strcmp(actual, expected) == 0);
    CHECK(fgetc(output) == EOF);
    CHECK(!ferror(output));
    CHECK(fclose(output) == 0);

    puts("Board tests passed.");
    return EXIT_SUCCESS;
}
