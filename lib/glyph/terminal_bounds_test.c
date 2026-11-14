#include "glyph_term.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void feed(glyph_term_t *t, const char *s)
{
    /* Split input as a PTY can, including inside numeric parameters. */
    for (; *s; s++) {
        glyph_term_feed(t, s, 1);
        assert(t->cx >= 0 && t->cx < t->cols);
        assert(t->cy >= 0 && t->cy < t->rows);
    }
}

int main(void)
{
    glyph_term_t *t = glyph_term_create(80, 24, 8, 16, 0, 0);
    assert(t);
    feed(t, "X\033[2147483647C");
    assert(t->cx == 79);
    feed(t, "Y"); /* Previously wrote through a negative column. */
    const char *huge = "\033[999999999999999999999999999999";
    const char finals[] = "ABCD";
    for (unsigned i = 0; i < sizeof(finals)-1; i++) {
        feed(t, "\033[12;40H");
        feed(t, huge);
        char end[] = { finals[i], 0 };
        feed(t, end);
        if (finals[i] == 'A') assert(t->cy == 0);
        if (finals[i] == 'B') assert(t->cy == 23);
        if (finals[i] == 'C') assert(t->cx == 79);
        if (finals[i] == 'D') assert(t->cx == 0);
        feed(t, "Z");
    }
    feed(t, "\033[99999999999999999999;99999999999999999999H");
    assert(t->cy == 23 && t->cx == 79);
    feed(t, "\033[2;3H\033[2C\033[1B");
    assert(t->cy == 2 && t->cx == 4);
    feed(t, "\033[0D\033[A");
    assert(t->cy == 1 && t->cx == 3);
    glyph_term_destroy(t);
    puts("terminal bounds tests passed");
}
