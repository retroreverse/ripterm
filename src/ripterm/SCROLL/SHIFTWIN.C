/* Move the window on scan line boundaries. */

#include <dos.h>

extern int MaxY, MaxX;  /* Used together in AsciiStatus */
extern void far SortCorners(), SuspendMouse(), ResumeMouse();
extern void far CopyPlanes(), MovePlanes();

/* Local call target for BCC. The object joiner resolves MoveRowsDown in its own module. */
void far MoveRowsDown() { }

/* Move the window on scan line boundaries. Uses SuspendMouse and ResumeMouse. */
void far ShiftWindow(int left, int top, int right, int bottom, volatile int x,
    int y)
{
    unsigned base = 0;  /* Base address */
    int height, remainder, column;  /* Vertical extent, Remainder, Column */

    SuspendMouse();
    SortCorners(&left, &top, &right, &bottom);
    height = bottom - top;
    if (!height)
        return;
    if ((remainder = left % 8))
        left -= remainder;
    if ((remainder = right % 8))
        left += 8 - remainder;
    if ((remainder = x % 8))
        left -= remainder;
    if (left < 0)
        left = 0;
    if (right < 0)
        right = 0;
    if (x < 0)
        x = 0;
    if (top < 0)
        top = 0;
    if (bottom < 0)
        bottom = 0;
    if (y < 0)
        y = 0;
    if (left > MaxX)
        left = MaxX;
    if (right > MaxX)
        right = MaxX;
    if (top > MaxY)
        top = MaxY;
    if (bottom > MaxY)
        bottom = MaxY;
    if (y > MaxY)
        y = MaxY;
    if (y + height - 1 > MaxY)
        return;
    if (y > top) {
        MoveRowsDown(0, left, top, right, bottom, y - top);
    } else {
        outportb(0x3ce, 5);
        outportb(0x3cf, 1);
        if (!left && right == 639) {
            CopyPlanes(0xa000, base + top * 80, 0xa000, base + y * 80,
                       (bottom - top) * 80 + 80);
        } else {
            MovePlanes(0xa000, base + (top * 80 + column),
                       0xa000, base + (y * 80 + (column = left >> 3)),
                       (right - left + 1) >> 3, bottom - top + 1, 80);
        }
        outportb(0x3ce, 5);
        outportb(0x3cf, 0);
    }
    ResumeMouse();
}
