/* Clear macros. */

extern char MacroList[];
extern long MacroTop;
extern char MacroTxtEraseAllMacros[];
extern int far ListFree();
extern int far ShowMouse();
extern int far HideMouse();
extern int far YesNo();

int far ClearMacroRows() { }
int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }

int far ClearMacros(long macro)
{
    int value;

    if (!(*(long *)MacroList)) {
        return 0;
    }
    value = YesNo(140, 80, MacroTxtEraseAllMacros, 1, -1);
    if (value == (-1) || !value) {
        return 0;
    }
    ListFree(MacroList, 1);
    MacroTop = 0L;
    ClearMacroRows();
    UnmarkMacros();
    ShowMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
