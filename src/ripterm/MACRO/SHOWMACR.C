/* Show macros. */

extern long MacroTop;  /* Macro top shared across routines */
extern char MacroFlag[];  /* Macro flag shared across routines */

/* Local call target for BCC. The object joiner resolves MacroLine in its own module. */
long far MacroLine() { }
/* Local call target for BCC. The object joiner resolves SetMacroRow in its own module. */
int far SetMacroRow() { }

/* Show macros. Calls SetMacroRow and MacroLine. */
void far ShowMacros(void)
{
    int i;
    char far *cursor;  /* Passed to MacroLine */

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
