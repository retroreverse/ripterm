/* Copy scan lines backward to scroll the window down. */

#include <dos.h>

extern void far SortCorners(), BackPlanes();

/* Copy scan lines backward to scroll the window down. Calls SortCorners and BackPlanes. */
void far MoveRowsDown(int page, int left, int top, int right, int bottom,
                      int lines)
{
    unsigned base;  /* Base address */
    int dest, column;  /* Destination address, Column */

    SortCorners(&left, &top, &right, &bottom);
    base = !page ? 0 : 0x8000;
    dest = bottom + lines;
    outportb(0x3ce, 5);
    outportb(0x3cf, 1);
    BackPlanes(0xa000, base + (bottom * 80 + column),
               0xa000, (dest * 80 + (column = (unsigned)(left >> 3))) + base,
               (right - left + 1) >> 3, bottom - top + 1, 80);
    outportb(0x3ce, 5);
    outportb(0x3cf, 0);
}
