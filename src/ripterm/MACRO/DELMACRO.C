/* Delete macros. */

extern long MacroList;
extern char MacroMarks[];
extern char MacroFlag[];
extern char MacroFmtDeleteThSMacroS[];
extern char MacroTxtEse[];
extern char DeleteMacrosFlag[];
extern char MacroTxtS[];
extern int far ShowMouse();
extern int far HideMouse();
extern int far YesNo();
extern long far Format();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }
int far CountMacros() { }
int far PositionMacro() { }
int far RemoveMacro() { }

int far DeleteMacros(long macro)
{
    int value, j;
    long offset;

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
