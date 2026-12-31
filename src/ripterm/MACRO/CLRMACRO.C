/* Clear macros. */

extern char MacroList[];  /* Macro list shared across routines */
extern long MacroTop;  /* Macro top shared across routines */
extern char MacroTxtEraseAllMacros[];  /* Display text for ClearMacros */
extern int far ListFree();
extern int far ShowMouse();
extern int far HideMouse();
extern int far YesNo();

/* Local call target for BCC. The object joiner resolves ClearMacroRows in its own module. */
int far ClearMacroRows() { }
/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }

/* Clear macros. Uses YesNo and ShowMouse. */
int far ClearMacros(long macro)
{
    int value;  /* Result from YesNo */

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
