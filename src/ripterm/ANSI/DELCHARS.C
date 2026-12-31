/* Delete characters at the cursor. */

extern char CursorCol;
extern char CursorRow;
extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextCols;
extern int WorkBuf, WorkSeg;
extern int far bar();
extern int far putimage();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far BeginPaint();
extern int far EndPaint();
extern int far GetImage();

int far BackFill() {}

void far DeleteChars(int count)
{
    int width, y;
    int x;
    int height;

    if ((!!TextLeft || !!TextRight) && CursorCol < TextCols) {
        BeginPaint();
        BackFill(0);
        width = CellWidth();
        height = CellHeight();
        x = ScreenX(CursorCol, TextLeft);
        y = ScreenY(CursorRow, TextTop);
        BeginPaint();
        if (CursorCol == (TextCols - 1)) {
            bar(x, y, (x + width) - 1, (y + height) - 1);
        } else {
            if ((CursorCol + count) >= TextCols) {
                bar(x, y, ((ScreenX(TextCols - 1, TextLeft)) + width) - 1,
                    (y + height) - 1);
            } else {
                GetImage(x + (width * count), y,
                         ((ScreenX(TextCols - 1, TextLeft)) + width) - 1,
                         (y + height) - 1, WorkBuf, WorkSeg);
                putimage(x, y, WorkBuf, WorkSeg, 0);
                bar(((ScreenX(TextCols - 1, TextLeft)) + width) -
                        (width * count),
                    y, ((ScreenX(TextCols - 1, TextLeft)) + width) - 1,
                    (y + height) - 1);
            }
        }
        EndPaint();
    }
}
