/* Edit marked. */

extern long MacroHead;  /* Macro head shared across routines */
extern long MacroTop;  /* Macro top shared across routines */
extern char MacroMarks[];  /* Macro marks shared across routines */
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }
/* Local call target for BCC. The object joiner resolves CountMacros in its own module. */
int far CountMacros() { }
/* Local call target for BCC. The object joiner resolves NewMacro in its own module. */
int far NewMacro() { }
/* Local call target for BCC. The object joiner resolves EditMacro in its own module. */
int far EditMacro() { }

/* Edit marked. Uses CountMacros and ShowMouse. */
void far EditMarked(long macro)
{
    int i;

    if (!(CountMacros())) {
        NewMacro();
        if (!MacroTop) {
            MacroTop = MacroHead;
        }
    } else {
        i = 1;
        while (i <= 5) {
            if ((MacroMarks[i * 56]) != 0 && !(EditMacro(i))) {
                break;
            }
            i++;
        }
    }
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(macro);
    ShowMouse();
}
