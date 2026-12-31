/* Move the macro list back five rows. */

#include <dos.h>

extern unsigned MacroList, MacroCountHi, MacroHomeValue;  /* Used together in MacroHome */
typedef struct Row {
    struct Row far *next, far *prev;  /* Link to the next entry, Link to the preceding entry */
} Row;
extern Row far *MacroTop;  /* Macro top shared across routines */
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves DrawMacros in its own module. */
int far DrawMacros() { }
/* Local call target for BCC. The object joiner resolves ShowMacros in its own module. */
int far ShowMacros() { }
/* Local call target for BCC. The object joiner resolves UnmarkMacros in its own module. */
int far UnmarkMacros() { }

/* Move the macro list back five rows. Uses ShowMacros and ShowMouse. */
int far MacroHome(long window)
{
    int count;  /* Element count */
    Row far *row;  /* Result from MK_FP */

    if ((long)MK_FP(MacroCountHi, MacroList) <= 5L
        || !MK_FP(MacroHomeValue, FP_OFF(MacroTop)) || !MacroTop->prev) {
        return 0;
    }
    row = MK_FP(MacroHomeValue, FP_OFF(MacroTop));
    count = 0;
    do {
        if (row->prev) {
            row = row->prev;
            count++;
        } else {
            break;
        }
    } while (count < 5);
    _AX = FP_SEG(row);
    _DX = FP_OFF(row);
    MacroHomeValue = _AX;
    FP_OFF(MacroTop) = _DX;
    ShowMacros();
    UnmarkMacros();
    HideMouse();
    DrawMacros(window);
    ShowMouse();
    return 1;
}
