/* Delete macros. */

extern long MacroList;  /* Macro list shared across routines */
extern char MacroMarks[];  /* Macro marks shared across routines */
extern char MacroFlag[];  /* Macro flag shared across routines */
extern char MacroFmtDeleteThSMacroS[];  /* Format template for DeleteMacros */
extern char MacroTxtEse[];  /* Display text for DeleteMacros */
extern char DeleteMacrosFlag[];  /* Referenced by DeleteMacros */
extern char MacroTxtS[];  /* Display text for DeleteMacros */
extern int far ShowMouse();
extern int far HideMouse();
extern int far YesNo();
extern long far Format();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }
/* Local call target for BCC. The object joiner resolves CountMacros in its own module. */
int far CountMacros() { }
/* Local call target for BCC. The object joiner resolves PositionMacro in its own module. */
int far PositionMacro() { }
/* Local call target for BCC. The object joiner resolves RemoveMacro in its own module. */
int far RemoveMacro() { }

/* Delete macros. Uses CountMacros and ShowMouse. */
int far DeleteMacros(long macro)
{
    int value, j;  /* Result from CountMacros */
    long offset;  /* Result from Format */

    if (!MacroList) {
        return 0;
    }
    if (!(value = CountMacros())) {
        return 0;
    }
    offset = Format(MacroFmtDeleteThSMacroS, (value > 1 ? MacroTxtEse :
        DeleteMacrosFlag), (value > 1 ? MacroTxtS : MacroFlag));
    if (YesNo(369, 8, offset, 1, -1)) {
        j = 5;
        for (; j >= 1; j--) {
            if ((MacroMarks[j * 56]) != 0) {
                RemoveMacro(j);
            }
        }
        PositionMacro();
    }
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
