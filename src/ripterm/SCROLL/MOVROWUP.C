/* Move rows up. */

#include <dos.h>

extern char TextLeft;  /* Text left shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int ScrollStep;  /* Scroll step shared across routines */
extern int MaxY;  /* Maximum y shared across routines */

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
                    unsigned dstOff, unsigned width, unsigned height,  /* Group of 3 shared values */
                    unsigned stride);
void far setfillstyle(int pattern, int color);

/* Local call target for BCC. The object joiner resolves FillPlanes in its own module. */
void far FillPlanes(int page, int left, int top, int right, int bottom,
                    int color) {}

/* Move rows up. Uses SortCorners and FillPlanes. */
void far MoveRowsUp(int page, int left, int top, int right, int bottom,
                    int clearOnly, int color)
{
    int rows, column;  /* Rows, Column */
    unsigned pageOff;  /* Page off */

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
