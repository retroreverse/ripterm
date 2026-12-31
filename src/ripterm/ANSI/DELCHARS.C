/* Delete characters at the cursor. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern int WorkBuf, WorkSeg;  /* Used together in ClearLink */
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

/* Delete characters at the cursor. Uses BeginPaint and EndPaint. */
void far DeleteChars(int count)
{
    int width, y;  /* Result from CellWidth */
    int x;
    int height;  /* Result from CellHeight */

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
