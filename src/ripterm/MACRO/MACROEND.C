/* Macro end. */

extern long MacroList;  /* Macro list shared across routines */
extern long MacroTail;  /* Macro tail shared across routines */
extern char far *MacroTop;  /* Macro top shared across routines */
extern int far ListNext();
extern long far ListForward();
extern long far ListBack();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }

/* End macro. Uses ListNext and ShowMouse. */
int far MacroEnd(long macro)
{
    long offset;  /* Result from ListForward */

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
