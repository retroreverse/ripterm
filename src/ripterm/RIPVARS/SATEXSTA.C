/* Save text state. */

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
extern long AnsiState;
extern int far movmem();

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
