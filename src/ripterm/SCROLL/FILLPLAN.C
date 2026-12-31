/* Fill a rectangle in all four EGA planes. */

#include <dos.h>
#include <mem.h>

/* Fill a rectangle in all four EGA planes. Calls outportb. */
void far FillPlanes(int page, int left, int top, int right, int bottom,
                    int color)
{
    unsigned width, height, row;  /* Horizontal extent, Vertical extent */
    char far *dest;  /* Result from MK_FP */

    outportb(0x3ce, 5);
    outportb(0x3cf, 2);
    outportb(0x3ce, 8);
    outportb(0x3cf, 255);
    width = (right - left + 1) >> 3;
    height = bottom - top + 1;
    dest = MK_FP(!page ? 0xa000 : 0xa800, top * 80 + (left >> 3));
    for (row = 0; row < height; row++, dest += 80) {
        __memset__(dest, color, width);
    }
    outportb(0x3ce, 5);
    outportb(0x3cf, 0);
}
