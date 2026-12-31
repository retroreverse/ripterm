/* Find entry. */

extern long HostBuffer;  /* Host buffer shared across routines */
extern char Marked[];  /* Marked shared across routines */
extern char PhoneRowState[];  /* Phone row state shared across routines */
extern char PhoneioTxtOneMomentPlease[];  /* Display text for CopyEntries */
extern char PhoneioTxtEnterTextSearch[];  /* Display text for FindEntry */
extern char PhoneioTxtSearching[];  /* Display text for FindEntry */
extern char PhoneioTxtTextNotFound[];  /* Display text for FindEntry */
extern char PhoneEntry[];  /* Phone entry shared across routines */
extern int far movmem();
extern int far setmem(char far *, int, char);
extern int far sprintf();
extern int far Message();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far ReadEntry();

/* Local call target for BCC. The object joiner resolves SearchEntry in its own module. */
int far SearchEntry() { }
/* Local call target for BCC. The object joiner resolves PositionEntry in its own module. */
int far PositionEntry() { }

/* Find entry. Uses Prompt and PositionEntry. */
void far FindEntry(long window)
{
    int i, j;
    long offset;  /* Result from Notice */
    int temp;
    char far *cursor;  /* Current position */
    char buf[100];  /* Passed to setmem */
    char buf2[26];  /* Buffer 2 */

    i = 0;
    temp = 0;
    (*(char *)buf2) = 0;
    setmem(buf, 100, (char)0);
    if (Prompt(150, 40, buf2, 24, PhoneioTxtEnterTextSearch, 531)) {
        cursor = buf2;
        if ((*(char far *)cursor) == 43) {
            (*(int *)(char *)&cursor)++;
            movmem(Marked, buf, 100);
            if ((*(char far *)cursor) == 33) {
                i = 1;
                (*(int *)(char *)&cursor)++;
            }
        } else {
            if ((*(char far *)cursor) == 33) {
                i = 1;
                (*(int *)(char *)&cursor)++;
                if ((*(char far *)cursor) == 43) {
                    (*(int *)(char *)&cursor)++;
                    movmem(Marked, buf, 100);
                }
            }
        }
        sprintf(HostBuffer, PhoneioTxtSearching, cursor);
        offset = Notice(0, 7, 0, 1, 60, 60, HostBuffer,
            PhoneioTxtOneMomentPlease);
        j = 0;
        do {
            if (!(ReadEntry(j, PhoneEntry))) {
                break;
            }
            if (SearchEntry(PhoneEntry, cursor)) {
                (*(char *)&buf[j]) = 1;
                temp++;
            }
            j++;
        } while (j < 100);
        if (offset) {
            CloseWindow(offset);
        }
        if (!temp) {
            Message(-1, PhoneioTxtTextNotFound);
        } else {
            if (i) {
                j = 0;
                do {
                    (*(char *)&buf[j]) = (char)(!(*(signed char *)&buf[j]));
                    j++;
                } while (j < 100);
            }
            movmem(buf, Marked, 100);
            j = 0;
            do {
                PhoneRowState[j * 56] = 0;
                j++;
            } while (j < 10);
            PositionEntry(window);
        }
    }
}
