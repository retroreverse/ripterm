/* Position macro. */

extern long MacroList;  /* Macro list shared across routines */
extern long MacroHead;  /* Macro head shared across routines */
extern long MacroTail;  /* Macro tail shared across routines */
extern long MacroTop;  /* Macro top shared across routines */
extern int far ListNext();
extern long far ListBack();

/* Position macro. Calls ListNext and ListBack. */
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
