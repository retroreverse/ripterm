/* Clear from the cursor to the bottom of the text area. */

extern char Vt102, CursorCol, CursorRow, TextLeft, TextTop, TextBottom;
extern char TextCols;
extern int StatusVisible, MaxY;
extern char far *AnsiState;
extern void far bar();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern void far BeginPaint();
extern void far EndPaint();

void far BackFill() {}

#define BACKGROUND (*(int far *)(AnsiState + 6))
#define RIGHT (ScreenX(TextCols - 1, TextLeft) + CellWidth() - 1)
#define BOTTOM(r) (ScreenY(r, TextTop) + CellHeight() - 1)

void far EraseScreen(void)
{
    int row, rows;
    int bottom, color;

    rows = TextBottom - TextTop + 1;
    BeginPaint();
    color = BACKGROUND;
    if (Vt102 != 0)
        BACKGROUND = 0;
    BackFill(BACKGROUND);
    bar(ScreenX(CursorCol, TextLeft), ScreenY(CursorRow, TextTop), RIGHT,
        BOTTOM(CursorRow));
    bottom = ScreenY(rows - 1, TextTop);
    if (StatusVisible && MaxY - 13 <= bottom) {
        for (row = CursorRow + 1; row < rows - 1; row++)
            bar(ScreenX(0, TextLeft), ScreenY(row, TextTop), RIGHT,
                BOTTOM(row));
    } else {
        for (row = CursorRow + 1; row < rows; row++)
            bar(ScreenX(0, TextLeft), ScreenY(row, TextTop), RIGHT,
                BOTTOM(row));
    }
    BACKGROUND = color;
    EndPaint();
}
