#include "lesson.h"

#include <stdlib.h>

int main(void)
{
    Board board;

    board_init(&board);
    lesson_print(&board, stdout);
    return fflush(stdout) == EOF || ferror(stdout) ? EXIT_FAILURE : EXIT_SUCCESS;
}
