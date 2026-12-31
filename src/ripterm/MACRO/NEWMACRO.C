/* New macro. */

extern char far *MessageBuf;  /* Working buffer used by AboutPanel */
extern char MacroTxtEnterKeystrokeThat[];  /* Display text for NewMacro */
extern char MacroTxtWantEditSpaceAbort[];  /* Display text for NewMacro */
extern char MacroTxtKeystrokeDialog[];  /* Display text for NewMacro */
extern char MacroFmtSTextSendF1HelpCon[];  /* Format template for NewMacro */
extern char MacroTxtMacroText[];  /* Display text for EditMacro */
extern int far farfree();
extern int far strcpy();
extern int far strlen();
extern long far FindMacro();
extern long far GetMemory();
extern long far Format();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far LowMemory();
extern int far ShowHelp();
extern long far PeekMacroKey();
extern long far GetMacroKey();
extern long far MacroKeyName();

/* Local call target for BCC. The object joiner resolves AddMacro in its own module. */
long far AddMacro() { }

/* Determine the new macro. Uses Notice and CloseWindow. */
long far NewMacro(void)
{
    long length;  /* Result from GetMemory */
    long offset;  /* Result from Notice */
    char far *cursor;  /* Result from FindMacro */
    long offset2;  /* Result from GetMacroKey */
    long result;  /* Value returned to the caller */

    result = 0L;
    if (!(offset = Notice(7, 7, 1, 1, 129, 10, MacroTxtEnterKeystrokeThat,
        MacroTxtWantEditSpaceAbort))) {
        LowMemory(0L, MacroTxtKeystrokeDialog);
        return 0L;
    }
    for (;;) {
        if (PeekMacroKey()) {
            offset2 = GetMacroKey();
            if (offset2 == 14624L) {
                break;
            }
            if (offset2 == 15104L) {
                ShowHelp(366);
            } else {
                (*(char far *)MessageBuf) = 0;
                if ((cursor = (char far *)FindMacro(offset2))) {
                    strcpy(MessageBuf, (*(long far *)(cursor + 4)));
                    if (Prompt(10, 25, MessageBuf, 68,
                        Format(MacroFmtSTextSendF1HelpCon,
                        MacroKeyName((*(long far *)cursor))), 367)) {
                        length = GetMemory((strlen(MessageBuf)) + 1);
                        if (length) {
                            strcpy(length, MessageBuf);
                            if ((*(long far *)(cursor + 4))) {
                                farfree((*(long far *)(cursor + 4)));
                            }
                            (*(long far *)(cursor + 4)) = length;
                        } else {
                            LowMemory((((long)(unsigned)(strlen(MessageBuf)))
                                + 1L), MacroTxtMacroText);
                        }
                    }
                } else {
                    if (Prompt(10, 25, MessageBuf, 68,
                        Format(MacroFmtSTextSendF1HelpCon,
                        MacroKeyName(offset2)), 367)) {
                        if (!(AddMacro(offset2, MessageBuf))) {
                            LowMemory(0L, MacroTxtMacroText);
                            result = 0L;
                        } else {
                            result = offset2;
                        }
                    }
                }
            }
        }
    }
    CloseWindow(offset);
    return result;
}
