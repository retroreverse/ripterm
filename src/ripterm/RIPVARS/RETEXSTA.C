/* Restore text state. */

extern char SavedAnsi[];  /* Shared by RestoreTextState and SaveTextState */
extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char WrapPending;  /* Wrap pending shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern char ScrollTop;  /* Scroll top shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char SavedCol;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedRow;  /* Shared by RestoreTextState and SaveTextState */
extern char VarFlag2;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedWrap;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedLeft;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedRight;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedTop;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedBottom;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedCols;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedRows;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedScrollTop;  /* Shared by RestoreTextState and SaveTextState */
extern char SavedScrollBottom;  /* Shared by RestoreTextState and SaveTextState */
extern char VarFlag3;  /* Shared by RestoreTextState and SaveTextState */
extern char AutoWrap;  /* Auto wrap shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char VarFmtCannotLoadFontD[];  /* Format template for RestoreTextState */
extern char VarTxtCannotLoadDefaultS[];  /* Display text for RestoreTextState */
extern long AnsiState;  /* ANSI state shared across routines */
extern int far movmem();
extern int far ReadFont();
extern int far BlinkCaret();
extern int far HideCaret();
extern int far FontMetrics();
extern int far Message();
extern int far Quit();

/* Restore text state. Uses HideCaret and BlinkCaret. */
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
