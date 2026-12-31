/* Insert blank characters at the cursor. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern int WorkBuf, WorkSeg;  /* Used together in ClearLink */
extern char far *AnsiState;  /* ANSI state shared across routines */
extern int far bar();
extern int far putimage();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far BeginPaint();
extern int far EndPaint();
extern int far GetImage();

/* Local call target for BCC. The object joiner resolves BackFill in its own module. */
int far BackFill() {}

/* Insert blank characters at the cursor. Uses BeginPaint and EndPaint. */
void far InsertChars(int count)
{
    int x, y;
    int width;  /* Result from CellWidth */
    int height;  /* Result from CellHeight */

    if ((!!TextLeft || !!TextRight) && CursorCol < TextCols) {
        BeginPaint();
        BackFill((*(int far *)(AnsiState + 6)));
        width = CellWidth();
        height = CellHeight();
        x = ScreenX(CursorCol, TextLeft);
        y = ScreenY(CursorRow, TextTop);
        if (CursorCol == (TextCols - 1)) {
            bar(x, y, (x + width) - 1, (y + height) - 1);
        } else {
            if ((CursorCol + count) >= TextCols) {
                count = TextCols - CursorCol;
                bar(x, y, (x + (width * count)) - 1, (y + height) - 1);
            } else {
                if ((CursorCol + (count << 1)) >= TextCols) {
                    GetImage(x, y,
                             (x + (((TextCols - CursorCol) - count) * width)) -
                                 1,
                             (y + height) - 1, WorkBuf, WorkSeg);
                    putimage(x + (count * width), y, WorkBuf, WorkSeg, 0);
                    bar(x, y, (x + (width * count)) - 1, (y + height) - 1);
                } else {
                    GetImage(
                        x, y,
                        (((ScreenX(TextCols - 1, TextLeft)) + width) - 1) -
                            (width * count),
                        (y + height) - 1, WorkBuf, WorkSeg);
                    putimage(x + (count * width), y, WorkBuf, WorkSeg, 0);
                    bar(x, y, (x + (width * count)) - 1, (y + height) - 1);
                }
            }
        }
        EndPaint();
    }
}
