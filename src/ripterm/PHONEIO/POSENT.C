/* Position entry. */

extern int FirstEntry;
extern char Marked[];
extern char PhoneRowState[];
extern int far LimitPage();
extern int far CountMarked();
extern int far MarkedEntry();
extern int far ShowRows();
extern int far LoadPage();

void far PositionEntry(long entry)
{
    int i;

    if (!(CountMarked())) {
    resume:;
        FirstEntry = 0;
    } else {
        FirstEntry = MarkedEntry(0);
        if (FirstEntry < 10) {
            goto resume;
        }
        LimitPage();
    }
    i = 0;
    do {
        PhoneRowState[i * 56] = Marked[FirstEntry + i];
        i++;
    } while (i < 10);
    LoadPage();
    ShowRows(entry);
}
