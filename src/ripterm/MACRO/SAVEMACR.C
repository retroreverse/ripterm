/* Save macros. */

extern long MessageBuf;
extern long MacroHead;
extern char MacroTxtBlank[];
extern char MacroTxtRiptermKey[];
extern char MacroTxtSaveMacroSWhatFile[];
extern char MacroTxtNoSpacesAllowedFil[];
extern char MacroTxtInvalidFilename[];
extern char MacroTxtOverwriteExistingF[];
extern char MacroTxtW[];
extern char MacroFmtCannotOpenFileS[];
extern char MacroFmt08LxS[];
extern char MacroTxtErrorWritingFile[];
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

long far MacroLine() { }

int far SaveMacros(void)
{
    long offset;
    char far *cursor;
    char far *cursor2;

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
