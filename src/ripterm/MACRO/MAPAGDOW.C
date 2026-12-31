/* Macro page down. */

extern long MacroList;
extern long MacroTail;
extern char far *MacroTop;
extern int far ListNext();
extern long far ListBack();
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }

int far MacroPageDown(long macro)
{
    if (MacroList <= 5L || !MacroTop || !(*(long far *)MacroTop) ||
        !(ListNext(MacroTop, 4))) {
        return 0;
    }
    MacroTop = (char far *)ListBack(MacroTail, 4L);
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
    return 1;
}
