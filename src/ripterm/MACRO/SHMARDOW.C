/* Shift marks down. */

extern char MacroTxtTL[];  /* Display text for ShiftMarksDown */
extern char MacroMarks[];  /* Macro marks shared across routines */
extern char MacroCtrl;  /* Shared by ShiftMarksUp and ShiftMarksDown */

/* Shift marks down. Called by MacroUp. */
void far ShiftMarksDown(void)
{
    int i;

    i = 5;
    while (i > 1) {
        MacroMarks[i * 56] = MacroTxtTL[i * 56];
        i--;
    }
    MacroCtrl = 0;
}
