/* Show macros. */

extern long MacroTop;
extern char MacroFlag[];

long far MacroLine() { }
int far SetMacroRow() { }

void far ShowMacros(void)
{
    int i;
    char far *cursor;

    cursor = (*(char far * *)&MacroTop);
    i = 1;
    for (; i <= 5; i++) {
        if (!cursor) {
        doSetMacroRow:;
            SetMacroRow(i, MacroFlag);
        } else {
            if (!(*(long far *)(cursor + 8))) {
                goto doSetMacroRow;
            }
            SetMacroRow(i, MacroLine(cursor, 1));
        }
        if (cursor) {
            cursor = (*(char far * far *)cursor);
        }
    }
}
