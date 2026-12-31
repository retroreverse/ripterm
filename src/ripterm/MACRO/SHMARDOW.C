/* Shift marks down. */

extern char MacroTxtTL[];
extern char MacroMarks[];
extern char MacroCtrl;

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
