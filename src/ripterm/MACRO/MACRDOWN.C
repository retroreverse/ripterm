/* Macro down. */

extern long MacroList;
extern char far *MacroTop;
extern int far ListNext();
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far ShiftMarksUp() { }

int far MacroDown(long macro)
{
    if (MacroList <= 5L || !MacroTop || !(*(long far *)MacroTop) ||
        !(ListNext(MacroTop, 4))) {
        return 0;
    }
    MacroTop = (*(char far * far *)MacroTop);
    ShowMacros();
    ShiftMarksUp();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
