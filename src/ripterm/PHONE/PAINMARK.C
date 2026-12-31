/* Paint marks. */

extern char Marked[];  /* Marked shared across routines */
extern char TermTxt250[];  /* Display text for EditEntries */
extern char PhoneRowState[];  /* Phone row state shared across routines */
extern int far HideMouse();
extern int far ShowButton();

/* Paint marks. Calls HideMouse and ShowButton. */
void far PaintMarks(long entry)
{
    int i;

    i = 0;
    do {
        Marked[i] = 0;
        HideMouse();
        if (i < 10) {
            PhoneRowState[i * 56] = 0;
            ShowButton(entry, i + 1, TermTxt250);
        }
        i++;
    } while (i < 100);
}
