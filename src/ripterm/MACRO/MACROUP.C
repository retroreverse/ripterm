/* Macro up. */

extern long MacroList;  /* Macro list shared across routines */
extern char far *MacroTop;  /* Macro top shared across routines */
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves ShiftMarksDown in its own module. */
int far ShiftMarksDown() { }

/* Determine the macro up. Uses ShowMacros and ShowMouse. */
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
