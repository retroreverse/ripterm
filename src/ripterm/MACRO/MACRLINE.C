/* Macro line. */

extern char MacroTxtNoNode[];  /* Display text for MacroLine */
extern char MacroTxtNoData[];  /* Display text for MacroLine */
extern char MacroFmtS[];  /* Format template for MacroLine */
extern char MacroTxtNoOutput[];  /* Display text for MacroLine */
extern char MacroLineBuf[];  /* Working buffer used by MacroLine */
extern int far strcat();
extern int far strcpy();
extern long far Format();
extern long far MacroKeyName();

/* Macro line. Return MacroLineBuf. */
long far MacroLine(char far *macro, int slot)
{
    char far *cursor;  /* Current position */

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
