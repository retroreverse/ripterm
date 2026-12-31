/* Edit macro. */

extern long MacroTop;  /* Macro top shared across routines */
extern char MacroTxtMacroText[];  /* Display text for EditMacro */
extern char MacroTxtEditMacroUseBefore[];  /* Display text for EditMacro */
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();
extern long far ListForward();
extern int far Prompt();
extern int far LowMemory();

/* Local call target for BCC. The object joiner resolves MacroLine in its own module. */
long far MacroLine() { }

/* Edit macro. Uses ListForward and LowMemory. */
int far EditMacro(int slot)
{
    int i;
    char far *cursor;  /* Result from ListForward */
    char far *cursor2;  /* Cursor 2 */
    long offset;  /* Result from MacroLine */
    long length;  /* Result from GetMemory */
    char buf[62];  /* Passed to strcpy */

    i = 1;
    cursor = (char far *)ListForward(MacroTop, (long)(slot - 1));
    offset = MacroLine(cursor, 0);
    strcpy(buf, offset);
    if (Prompt(10, 25, buf, 68, MacroTxtEditMacroUseBefore, 367)) {
        if (!(length = GetMemory((strlen(buf)) + 1))) {
            LowMemory((((long)(unsigned)(strlen(buf))) + 1L),
                MacroTxtMacroText);
            return 0;
        }
        cursor2 = (*(char far * far *)(cursor + 8));
        strcpy(length, buf);
        if ((*(long far *)(cursor2 + 4))) {
            farfree((*(long far *)(cursor2 + 4)));
        }
        (*(long far *)(cursor2 + 4)) = length;
    } else {
        i = 0;
    }
    return i;
}
