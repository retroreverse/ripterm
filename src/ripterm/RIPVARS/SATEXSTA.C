/* Save text state. */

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
extern long AnsiState;  /* ANSI state shared across routines */
extern int far movmem();

/* Save text state. Calls movmem. */
void far SaveTextState(void)
{
    SavedCol = CursorCol;
    SavedRow = CursorRow;
    SavedWrap = WrapPending;
    SavedLeft = TextLeft;
    SavedRight = TextRight;
    SavedTop = TextTop;
    SavedBottom = TextBottom;
    SavedCols = TextCols;
    SavedRows = TextRows;
    VarFlag2 = AutoWrap;
    SavedScrollTop = ScrollTop;
    SavedScrollBottom = ScrollBottom;
    VarFlag3 = FontNumber;
    movmem(AnsiState, SavedAnsi, 18);
}
