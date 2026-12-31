/* Draw a raised or depressed label and set the hot key limits. */

#include <graphics.h>

extern int ButtonState, HotlabelValue, HotlabelValue2;  /* Used together in PaintLabel */
extern char DialogTxtTilde[];  /* Display text for ShowButton */
extern int far CountChar(char *, char);
extern void far Panel(), far Bevel(), far RaiseEdge(), far SunkenRim();
extern void far DrawLabel(), far PlainLabel();

#define MARKS (textwidth(DialogTxtTilde) * CountChar(label, '~'))
#define INNER x + dx, y + dy, *right - dx, *bottom - dy
#define RIM x - 1, y - 1, *right + 1, *bottom + 1

/* Draw a raised or depressed label and set the hot key limits. Called by ButtonLabel and
   ShowButton. */
void far PaintLabel(int x, int y, int flags, char *label, int *right,
                    int *bottom, int face, int size, int active,
                    int color, int down)
{
    int width, height, dx, dy, left, base;  /* Result from textwidth, Result from textheight, Dx, Dy, Passed to PlainLabel, Base address */

    if (face == -1)
        face = 0;
    settextstyle(face, 0, size);
    settextjustify(0, 0);
    width = textwidth(label) - MARKS;
    height = textheight(label);
    *right = x + width + 21;
    *bottom = y + height + 12;
    if (!face && (flags & 1)) {
        *bottom -= 6;
        dx = 2;
        dy = 2;
    } else {
        dx = 4;
        dy = 3;
    }

    if (active)
        ;                           /* same border for either state */
    if (down) {
        Panel(INNER, ~color & 15, ~color & 15, 1);
        Bevel(INNER, dx, dy, 0, 15, 7, 0);
        if (ButtonState)
            SunkenRim(RIM);
        setcolor(15);
    } else {
        Panel(INNER, color, color, 1);
        RaiseEdge(INNER, dx, dy);
        if (ButtonState)
            SunkenRim(RIM);
        setcolor(0);
    }

    left = x + dx + 8;
    base = y + height + dy;
    if (!face) {
        if (flags & 1)
            base += 2;
        else
            base += 4;
    }
    if (flags & 2)
        PlainLabel(left, base, label);
    else
        DrawLabel(left, base, label);
    HotlabelValue = x + dx + 8;
    HotlabelValue2 = HotlabelValue + textwidth(label) - MARKS;
}
