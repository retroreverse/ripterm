/* Move the macro list back five rows. */

#include <dos.h>

extern unsigned MacroList, MacroCountHi, MacroHomeValue;
typedef struct Row {
    struct Row far *next, far *prev;
} Row;
extern Row far *MacroTop;
extern int far ShowMouse();
extern int far HideMouse();

int far DrawMacros() { }
int far ShowMacros() { }
int far UnmarkMacros() { }

int far MacroHome(long window)
{
    int count;
    Row far *row;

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
