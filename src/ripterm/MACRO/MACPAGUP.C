/* Macro page up. */

extern long MacroList;
extern long MacroHead;
extern char far *MacroTop;
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }

int far MacroPageUp(long macro)
{
    if (MacroList <= 5L || !MacroTop || !(*(long far *)(MacroTop + 4))) {
        return 0;
    }
    MacroTop = (*(char far * *)&MacroHead);
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
