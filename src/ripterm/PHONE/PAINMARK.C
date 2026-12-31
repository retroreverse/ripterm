/* Paint marks. */

extern char Marked[];
extern char TermTxt250[];
extern char PhoneRowState[];
extern int far HideMouse();
extern int far ShowButton();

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
