#ifndef LESSON_H
#define LESSON_H

#include "board.h"

/* Present the coordinate lesson, animating when stream is a terminal. */
void lesson_print(const Board *board, FILE *stream);

#endif
