/* Scroll the display up one text row. */

#include <dos.h>

extern void far SortCorners();
extern void far FillPlanes();
extern void far CopyPlanes();

void far ScrollHistory(int page, int left, int top, int right, int bottom)
{
    unsigned base;
    int dest;

    SortCorners(&left, &top, &right, &bottom);
    base = !page ? 0 : 0x8000;
    dest = top - 8;
    outportb(0x3ce, 5);
    outportb(0x3cf, 1);
    CopyPlanes(0xa000, base + top * 80, 0xa000, base + dest * 80,
               (bottom - top + 1) * 80);
    outportb(0x3ce, 5);
    outportb(0x3cf, 0);
    FillPlanes(page, left, bottom - 7, right, bottom, 0);
}
