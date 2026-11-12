#define _POSIX_C_SOURCE 200809L

#include "lesson.h"

#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

enum {
    CHARACTER_DELAY_MS = 25,
    COORDINATE_TICKS = 5,
    FIELD_DELAY_MS = 40
};

typedef struct {
    FILE *stream;
    bool animated;
    unsigned columns;
    unsigned rows;
} Presentation;

static const char horizontal_text[] =
    "The horizontal fields are marked with letters from 'a' to 'h'.";
static const char vertical_text[] =
    "The vertical fields are marked with numbers from 1 to 8.";
static const char total_text[] =
    "This makes the total chess fields of the board to be 8x8 or 64";

static Presentation presentation_for(FILE *stream)
{
    Presentation presentation = {stream, false, 80, 24};
    const char *term = getenv("TERM");
    struct winsize size;
    int descriptor = fileno(stream);

    if (descriptor < 0 || !isatty(descriptor) || term == NULL ||
        strcmp(term, "dumb") == 0) {
        return presentation;
    }

    presentation.animated = true;
    if (ioctl(descriptor, TIOCGWINSZ, &size) == 0) {
        if (size.ws_col > 0) {
            presentation.columns = size.ws_col;
        }
        if (size.ws_row > 0) {
            presentation.rows = size.ws_row;
        }
    }
    return presentation;
}

static void pause_output(Presentation *presentation, unsigned milliseconds)
{
    if (!presentation->animated || fflush(presentation->stream) == EOF) {
        return;
    }

    struct timespec delay = {
        .tv_sec = milliseconds / 1000,
        .tv_nsec = (long)(milliseconds % 1000) * 1000000L
    };
    while (nanosleep(&delay, &delay) == -1 && errno == EINTR) {
    }
}

static void type_text(Presentation *presentation, const char *text)
{
    for (; *text != '\0'; ++text) {
        fputc(*text, presentation->stream);
        pause_output(presentation, CHARACTER_DELAY_MS);
    }
    fputc('\n', presentation->stream);
}

static void print_letters(FILE *stream, size_t count)
{
    for (size_t file = 0; file < count; ++file) {
        if (file > 0) {
            fputc(' ', stream);
        }
        fputc('a' + (int)file, stream);
    }
}

static void print_horizontal(Presentation *presentation)
{
    FILE *stream = presentation->stream;
    size_t length = strlen(horizontal_text);
    /* Leave the last column free to avoid terminal auto-wrap ambiguity. */
    size_t width = presentation->columns > 1 ? presentation->columns - 1 : 1;
    size_t text_rows = (length + width - 1) / width;
    size_t cursor_rows = text_rows + 1;

    if (!presentation->animated || width < BOARD_SIZE * 2 - 1 ||
        cursor_rows >= presentation->rows) {
        for (size_t file = 0; file < BOARD_SIZE; ++file) {
            fprintf(stream, "%s%c", file == 0 ? "" : " ", 'a' + (int)file);
            pause_output(presentation, CHARACTER_DELAY_MS * COORDINATE_TICKS);
        }
        fputs("\n\n", stream);
        type_text(presentation, horizontal_text);
        fputc('\n', stream);
        return;
    }

    /* Reserve the whole block before drawing, even near the screen bottom.
       Each frame finishes on its last row, so wrapped text is safe to redraw. */
    for (size_t row = 0; row < cursor_rows; ++row) {
        fputc('\n', stream);
    }
    size_t ticks = length;
    if (ticks < BOARD_SIZE * COORDINATE_TICKS) {
        ticks = BOARD_SIZE * COORDINATE_TICKS;
    }
    for (size_t tick = 0; tick < ticks; ++tick) {
        size_t letters = tick / COORDINATE_TICKS + 1;
        size_t characters = tick + 1 < length ? tick + 1 : length;
        if (letters > BOARD_SIZE) {
            letters = BOARD_SIZE;
        }

        fprintf(stream, "\r\033[%zuA", cursor_rows);
        print_letters(stream, letters);
        fputs("\n\n", stream);
        for (size_t row = 0; row < text_rows; ++row) {
            size_t offset = row * width;
            size_t count = characters > offset ? characters - offset : 0;
            if (count > width) {
                count = width;
            }
            fwrite(horizontal_text + offset, 1, count, stream);
            if (row + 1 < text_rows) {
                fputc('\n', stream);
            }
        }
        pause_output(presentation, CHARACTER_DELAY_MS);
    }
    fputs("\n\n", stream);
}

static void pause_after_field(void *context)
{
    pause_output(context, FIELD_DELAY_MS);
}

void lesson_print(const Board *board, FILE *stream)
{
    Presentation presentation = presentation_for(stream);

    print_horizontal(&presentation);
    for (int rank = BOARD_SIZE; rank >= 1; --rank) {
        fprintf(stream, "%d\n", rank);
        pause_output(&presentation, CHARACTER_DELAY_MS * COORDINATE_TICKS);
    }
    fputc('\n', stream);
    type_text(&presentation, vertical_text);
    fputc('\n', stream);

    board_print_stepwise(board, stream,
                         presentation.animated ? pause_after_field : NULL,
                         &presentation);
    fputc('\n', stream);
    type_text(&presentation, total_text);
}
