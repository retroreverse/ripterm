/* Measure a button label without the hot key marks. */

#include <graphics.h>

extern char TextsizeTxtTilde[];
extern int far CountChar(char *, char);

void far LabelSize(char *label, int face, int size, int *height, int *width)
{
    int w, h;

    settextstyle(face, 0, size);
    settextjustify(0, 0);
    w = textwidth(label) - textwidth(TextsizeTxtTilde) * CountChar(label, '~');
    h = textheight(label);
    if (width)
        *width = w + 23;
    if (height)
        *height = h + 14;
}
