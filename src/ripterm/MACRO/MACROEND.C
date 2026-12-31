/* Macro end. */

extern long MacroList;
extern long MacroTail;
extern char far *MacroTop;
extern int far ListNext();
extern long far ListForward();
extern long far ListBack();
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }

int far MacroEnd(long macro)
{
    long offset;

    if (MacroList <= 5L || !MacroTop || !(*(long far *)MacroTop) ||
        !(ListNext(MacroTop, 4))) {
        return 0;
    }
    offset = ListForward(MacroTop, 5L);
    if (ListNext(offset, 4)) {
        MacroTop = (*(char far * *)&offset);
    } else {
        MacroTop = (char far *)ListBack(MacroTail, 4L);
    }
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
