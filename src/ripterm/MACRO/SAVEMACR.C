/* Save macros. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern long MacroHead;  /* Macro head shared across routines */
extern char MacroTxtBlank[];  /* Display text for LoadMacros */
extern char MacroTxtRiptermKey[];  /* Display text for LoadMacros */
extern char MacroTxtSaveMacroSWhatFile[];  /* Display text for SaveMacros */
extern char MacroTxtNoSpacesAllowedFil[];  /* Display text for LoadMacros */
extern char MacroTxtInvalidFilename[];  /* Display text for LoadMacros */
extern char MacroTxtOverwriteExistingF[];  /* Display text for SaveMacros */
extern char MacroTxtW[];  /* Display text for SaveMacros */
extern char MacroFmtCannotOpenFileS[];  /* Format template for ReadMacros */
extern char MacroFmt08LxS[];  /* Format template for SaveMacros */
extern char MacroTxtErrorWritingFile[];  /* Display text for SaveMacros */
extern int far fclose();
extern long far fopen();
extern int far fprintf();
extern int far strcpy();
extern long far strstr();
extern int far strupr();
extern int far CheckPath();
extern int far FileExists();
extern int far YesNo();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();

/* Local call target for BCC. The object joiner resolves MacroLine in its own module. */
long far MacroLine() { }

/* Save macros. Uses Prompt and MacroLine. */
int far SaveMacros(void)
{
    long offset;  /* Result from fopen */
    char far *cursor;  /* Current position */
    char far *cursor2;  /* Cursor 2 */

    strcpy(MessageBuf, MacroTxtRiptermKey);
    for (;;) {
        if (!(Prompt(10, 25, MessageBuf, 60, MacroTxtSaveMacroSWhatFile,
            368))) {
            return 0;
        }
        TrimLeft(MessageBuf);
        TrimRight(MessageBuf);
        strupr(MessageBuf);
        if (strstr(MessageBuf, MacroTxtBlank)) {
            Message(-1, MacroTxtNoSpacesAllowedFil);
        } else {
            if (!(CheckPath(MessageBuf))) {
                break;
            }
            Message(-1, MacroTxtInvalidFilename);
        }
    }
    if (FileExists(MessageBuf) && !(YesNo(70, 70, MacroTxtOverwriteExistingF,
        0, -1))) {
        return 0;
    }
    if (!(offset = fopen(MessageBuf, MacroTxtW))) {
        Message(-1, MacroFmtCannotOpenFileS, MessageBuf);
    }
    cursor = (*(char far * *)&MacroHead);
    while (cursor) {
        cursor2 = (*(char far * far *)(cursor + 8));
        if (cursor2 && (*(long far *)(cursor2 + 4)) && (fprintf(offset,
            MacroFmt08LxS, (*(long far *)cursor2), MacroLine(cursor, 0))) ==
            (-1)) {
            Message(-1, MacroTxtErrorWritingFile);
            fclose(offset);
            return 0;
        }
        cursor = (*(char far * far *)cursor);
    }
    fclose(offset);
    return 1;
}
