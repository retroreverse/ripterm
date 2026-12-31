/* Position macro. */

extern long MacroList;
extern long MacroHead;
extern long MacroTail;
extern long MacroTop;
extern int far ListNext();
extern long far ListBack();

void far PositionMacro(void)
{
    if (MacroList <= 5L) {
        MacroTop = MacroHead;
    } else {
        if (!(ListNext(MacroTop, 3))) {
            MacroTop = ListBack(MacroTail, 4L);
        }
    }
}
