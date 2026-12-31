/* Move rows up. */

#include <dos.h>

extern char TextLeft;
extern char TextTop;
extern char TextCols;
extern char ScrollBottom;
extern int StatusVisible;
extern int ScrollStep;
extern int MaxY;

void far bar(int left, int top, int right, int bottom);
int far RowPixels(int row);
int far CellHeight(void);
int far CellWidth(void);
int far ScreenX(int col, int left);
int far ScreenY(int row, int top);
void far SortCorners(int far *x1, int far *y1, int far *x2, int far *y2);
void far CopyPlanes(unsigned srcSeg, unsigned srcOff, unsigned dstSeg,
                    unsigned dstOff, unsigned count);
void far MovePlanes(unsigned srcSeg, unsigned srcOff, unsigned dstSeg,
                    unsigned dstOff, unsigned width, unsigned height,
                    unsigned stride);
void far setfillstyle(int pattern, int color);

void far FillPlanes(int page, int left, int top, int right, int bottom,
                    int color) {}

void far MoveRowsUp(int page, int left, int top, int right, int bottom,
                    int clearOnly, int color)
{
    int rows, column;
    unsigned pageOff;

    SortCorners(&left, &top, &right, &bottom);
    if (!clearOnly) {
        pageOff = !page ? 0 : 0x8000;
        rows = top - ScrollStep;
        outportb(0x3ce, 5);
        outportb(0x3cf, 1);
        if (left == 0 && right == 639) {
            CopyPlanes(0xa000, pageOff + top * 80,
                       0xa000, pageOff + rows * 80,
                       (bottom - top) * 80 + 80);
        } else {
            MovePlanes(0xa000, pageOff + (top * 80 + column),
                       0xa000, (rows * 80 + (column = (unsigned)(left >> 3))) +
                               pageOff,
                       (right - left + 1) >> 3,
                       bottom - top + 1, 80);
        }
        outportb(0x3ce, 5);
        outportb(0x3cf, 0);
    }
    rows = ScrollBottom - TextTop + 1;
    if (StatusVisible &&
        RowPixels(ScrollBottom) + CellHeight() - 1 >= MaxY - 13)
        rows--;
    if (color && CellWidth() == 7) {
        setfillstyle(1, color);
        bar(ScreenX(0, TextLeft),
            ScreenY(rows - 1, TextTop),
            ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1,
            ScreenY(rows - 1, TextTop) + CellHeight() - 1);
        return;
    }
    FillPlanes(page, left, ScreenY(rows - 1, TextTop), right,
               ScreenY(rows - 1, TextTop) + CellHeight() - 1, color);
}
