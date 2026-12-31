/* Shift marks up. */

extern char MacroMarks[];
extern char MacroCtrl[];
extern char ShiftMarksUpCtrl;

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
