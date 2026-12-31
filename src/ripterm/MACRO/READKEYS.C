/* Read macros. */

extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char ReadMacrosFlag[];  /* Referenced by ReadMacros */
extern char MacroTxtMacroText[];  /* Display text for EditMacro */
extern char MacroFmtCannotOpenFileS[];  /* Format template for ReadMacros */
extern char MacroTxtErrorReadingFile[];  /* Display text for ReadMacros */
extern char MacroTxtInvalidFileFormat[];  /* Display text for ReadMacros */
extern int far farfree();
extern int far fclose();
extern long far fgets();
extern long far fopen();
extern int far setmem(char far *, int, char);
extern int far strlen();
extern int far strncpy();
extern long far strtol();
extern long far FindMacro();
extern long far GetMemory();
extern int far StripEol();
extern int far Message();
extern int far LowMemory();

/* Local call target for BCC. The object joiner resolves AddMacro in its own module. */
long far AddMacro() { }

/* Read macros. Uses Message and AddMacro. */
int far ReadMacros(long path, int count)
{
    int value;  /* Result from strlen */
    char far *cursor;  /* Result from fopen */
    char far *cursor2;  /* Result from FindMacro */
    long offset;  /* Result from strtol */
    char temp;
    long offset2;  /* Result from GetMemory */

    if (!(cursor = (char far *)fopen(path, ReadMacrosFlag))) {
        if (count) {
            Message(-1, MacroFmtCannotOpenFileS, path);
        }
        for (;;) {
            return 0;
        check:;
            if (!(fgets(MessageBuf, 4096, cursor))) {
                if ((*(int far *)(cursor + 2)) & 32) {
                    goto dofclose2;
                }
                Message(-1, MacroTxtErrorReadingFile);
            } else {
                StripEol(MessageBuf);
                value = strlen(MessageBuf);
                if (!value) {
                    break;
                }
                if (value > 8) {
                    if (value > 76) {
                        (*(char far *)(MessageBuf + 76)) = 0;
                        value = 68;
                    }
                    temp = (*(char far *)(MessageBuf + 8));
                    (*(char far *)(MessageBuf + 8)) = 0;
                    offset = strtol(MessageBuf, 0L, 16);
                    (*(char far *)(MessageBuf + 8)) = temp;
                    if ((cursor2 = (char far *)FindMacro(offset))) {
                        offset2 = GetMemory(value + 1);
                        if (!offset2) {
                            LowMemory((long)(value + 1), MacroTxtMacroText);
                            goto dofclose;
                        }
                        setmem((*(char far * *)&offset2), value + 1, (char)0);
                        strncpy(offset2, MessageBuf + 8, value);
                        if ((*(long far *)(cursor2 + 4))) {
                            farfree((*(long far *)(cursor2 + 4)));
                        }
                        (*(long far *)(cursor2 + 4)) = offset2;
                        break;
                    }
                    if (AddMacro(offset, MessageBuf + 8)) {
                        break;
                    }
                    LowMemory((long)(value + 1), MacroTxtMacroText);
                } else {
                    Message(-1, MacroTxtInvalidFileFormat);
                }
            }
        dofclose:;
            fclose(cursor);
        }
    }
    if (!((*(int far *)(cursor + 2)) & 32)) {
        goto check;
    }
dofclose2:;
    fclose(cursor);
    return 1;
}
