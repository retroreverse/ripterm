/* Load page. */

extern int FirstEntry;
extern char Marked[];
extern char PhoneRowState[];
extern char PhoneEntry[];
extern int far ReadEntry();

int far FormatEntry() { }

int far LoadPage(void)
{
    int i;

    i = 0;
    do {
        if (!(ReadEntry(FirstEntry + i, PhoneEntry))) {
            return 0;
        }
        PhoneRowState[i * 56] = Marked[FirstEntry + i];
        FormatEntry(i, PhoneEntry);
        i++;
    } while (i < 10);
    return 1;
}
