/* Load macros. */

extern long MessageBuf;
extern long MacroHead;
extern long MacroTop;
extern char MacroTxtBlank[];
extern char MacroTxtRiptermKey[];
extern char MacroTxtNoSpacesAllowedFil[];
extern char MacroTxtInvalidFilename[];
extern char MacroTxtLoadWhichMacroFile[];
extern char MacroTxtFileNotFound[];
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

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }
int far ReadMacros() { }

int far LoadMacros(long macro)
{
    int result;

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
