/* Restore text state. */

extern char SavedAnsi[];
extern char CursorCol;
extern char CursorRow;
extern char WrapPending;
extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextBottom;
extern char TextCols;
extern char TextRows;
extern char ScrollTop;
extern char ScrollBottom;
extern char SavedCol;
extern char SavedRow;
extern char VarFlag2;
extern char SavedWrap;
extern char SavedLeft;
extern char SavedRight;
extern char SavedTop;
extern char SavedBottom;
extern char SavedCols;
extern char SavedRows;
extern char SavedScrollTop;
extern char SavedScrollBottom;
extern char VarFlag3;
extern char AutoWrap;
extern char FontNumber;
extern char VarFmtCannotLoadFontD[];
extern char VarTxtCannotLoadDefaultS[];
extern long AnsiState;
extern int far movmem();
extern int far ReadFont();
extern int far BlinkCaret();
extern int far HideCaret();
extern int far FontMetrics();
extern int far Message();
extern int far Quit();

void far RestoreTextState(void)
{
    HideCaret();
    if (VarFlag3 >= 5) {
        VarFlag3 = 0;
    }
    if (FontNumber != VarFlag3) {
        if (!(ReadFont((char)(FontNumber = VarFlag3)))) {
            Message(-1, VarFmtCannotLoadFontD, FontNumber);
            FontNumber = 0;
            if (!(ReadFont(FontNumber))) {
                Message(-1, VarTxtCannotLoadDefaultS);
                Quit(80);
            }
        }
        FontMetrics();
    }
    CursorCol = SavedCol;
    CursorRow = SavedRow;
    WrapPending = SavedWrap;
    AutoWrap = VarFlag2;
    TextLeft = SavedLeft;
    TextRight = SavedRight;
    TextTop = SavedTop;
    TextBottom = SavedBottom;
    TextCols = SavedCols;
    TextRows = SavedRows;
    ScrollTop = SavedScrollTop;
    ScrollBottom = SavedScrollBottom;
    movmem(SavedAnsi, AnsiState, 18);
    BlinkCaret();
}
