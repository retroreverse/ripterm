/* Macro line. */

extern char MacroTxtNoNode[];
extern char MacroTxtNoData[];
extern char MacroFmtS[];
extern char MacroTxtNoOutput[];
extern char MacroLineBuf[];
extern int far strcat();
extern int far strcpy();
extern long far Format();
extern long far MacroKeyName();

long far MacroLine(char far *macro, int slot)
{
    char far *cursor;

    (*(char *)MacroLineBuf) = 0;
    if (!macro) {
        return MacroTxtNoNode;
    }
    if (!(*(long far *)(macro + 8))) {
        return MacroTxtNoData;
    }
    cursor = (*(char far * far *)(macro + 8));
    if (slot) {
        strcpy(MacroLineBuf, Format(MacroFmtS, MacroKeyName((*(long far
            *)cursor))));
    }
    if (!(*(long far *)(cursor + 4))) {
        return MacroTxtNoOutput;
    }
    strcat(MacroLineBuf, (*(long far *)(cursor + 4)));
    return MacroLineBuf;
}
