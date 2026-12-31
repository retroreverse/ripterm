/* Macro page up. */

extern long MacroList;  /* Macro list shared across routines */
extern long MacroHead;  /* Macro head shared across routines */
extern char far *MacroTop;  /* Macro top shared across routines */
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }

/* Determine the macro page up. Uses ShowMacros and ShowMouse. */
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
