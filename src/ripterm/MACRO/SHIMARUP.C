/* Shift marks up. */

extern char MacroMarks[];  /* Macro marks shared across routines */
extern char MacroCtrl[];  /* Shared by ShiftMarksUp and ShiftMarksDown */
extern char ShiftMarksUpCtrl;  /* Referenced by ShiftMarksUp */

/* Shift marks up. Called by MacroDown. */
void far ShiftMarksUp(void)
{
    int i;

    i = 1;
    while (i < 5) {
        MacroMarks[i * 56] = MacroCtrl[i * 56];
        i++;
    }
    ShiftMarksUpCtrl = 0;
}
