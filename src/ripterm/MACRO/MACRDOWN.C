/* Macro down. */

extern long MacroList;  /* Macro list shared across routines */
extern char far *MacroTop;  /* Macro top shared across routines */
extern int far ListNext();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves ShiftMarksUp in its own module. */
int far ShiftMarksUp() { }

/* Determine the macro down. Uses ListNext and ShowMouse. */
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
