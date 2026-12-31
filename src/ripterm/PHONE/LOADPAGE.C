/* Load page. */

extern int FirstEntry;  /* First entry shared across routines */
extern char Marked[];  /* Marked shared across routines */
extern char PhoneRowState[];  /* Phone row state shared across routines */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far ReadEntry();

/* Local call target for BCC. The object joiner resolves FormatEntry in its own module. */
int far FormatEntry() { }

/* Load page. Calls ReadEntry and FormatEntry. */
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
