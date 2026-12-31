/* Edit macro. */

extern long MacroTop;
extern char MacroTxtMacroText[];
extern char MacroTxtEditMacroUseBefore[];
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far GetMemory();
extern long far ListForward();
extern int far Prompt();
extern int far LowMemory();

long far MacroLine() { }

int far EditMacro(int slot)
{
    int i;
    char far *cursor;
    char far *cursor2;
    long offset;
    long length;
    char buf[62];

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
