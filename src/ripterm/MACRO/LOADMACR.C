/* Load macros. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern long MacroHead;  /* Macro head shared across routines */
extern long MacroTop;  /* Macro top shared across routines */
extern char MacroTxtBlank[];  /* Display text for LoadMacros */
extern char MacroTxtRiptermKey[];  /* Display text for LoadMacros */
extern char MacroTxtNoSpacesAllowedFil[];  /* Display text for LoadMacros */
extern char MacroTxtInvalidFilename[];  /* Display text for LoadMacros */
extern char MacroTxtLoadWhichMacroFile[];  /* Display text for LoadMacros */
extern char MacroTxtFileNotFound[];  /* Display text for LoadMacros */
extern int far strcpy();
extern long far strstr();
extern int far strupr();
extern int far CheckPath();
extern int far ShowMouse();
extern int far HideMouse();
extern int far FileExists();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }
/* Local call target for BCC. The object joiner resolves ReadMacros in its own module. */
int far ReadMacros() { }

/* Load macros. Uses Prompt and ShowMouse. */
int far LoadMacros(long macro)
{
    int result;  /* Result from ReadMacros */

    strcpy(MessageBuf, MacroTxtRiptermKey);
    for (;;) {
        if (!(Prompt(10, 25, MessageBuf, 60, MacroTxtLoadWhichMacroFile,
            369))) {
            return 0;
        }
        TrimLeft(MessageBuf);
        TrimRight(MessageBuf);
        strupr(MessageBuf);
        if (strstr(MessageBuf, MacroTxtBlank)) {
            Message(-1, MacroTxtNoSpacesAllowedFil);
        } else {
            if (CheckPath(MessageBuf)) {
                Message(-1, MacroTxtInvalidFilename);
            } else {
                if (FileExists(MessageBuf)) {
                    break;
                }
                Message(-1, MacroTxtFileNotFound);
            }
        }
    }
    result = ReadMacros(MessageBuf, 1);
    if (!MacroTop) {
        MacroTop = MacroHead;
    }
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return result;
}
