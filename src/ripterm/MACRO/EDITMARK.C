/* Edit marked. */

extern long MacroHead;
extern long MacroTop;
extern char MacroMarks[];
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }
int far CountMacros() { }
int far NewMacro() { }
int far EditMacro() { }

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
