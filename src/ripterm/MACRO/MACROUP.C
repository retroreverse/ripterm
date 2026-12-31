/* Macro up. */

extern long MacroList;
extern char far *MacroTop;
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far ShiftMarksDown() { }

int far MacroUp(long macro)
{
    if (MacroList <= 5L || !MacroTop || !(*(long far *)(MacroTop + 4))) {
        return 0;
    }
    MacroTop = (*(char far * far *)(MacroTop + 4));
    ShowMacros();
    ShiftMarksDown();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
