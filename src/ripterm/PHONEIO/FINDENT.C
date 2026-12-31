/* Find entry. */

extern long HostBuffer;
extern char Marked[];
extern char PhoneRowState[];
extern char PhoneioTxtOneMomentPlease[];
extern char PhoneioTxtEnterTextSearch[];
extern char PhoneioTxtSearching[];
extern char PhoneioTxtTextNotFound[];
extern char PhoneEntry[];
extern int far movmem();
extern int far setmem(char far *, int, char);
extern int far sprintf();
extern int far Message();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far ReadEntry();

int far SearchEntry() { }
int far PositionEntry() { }

void far FindEntry(long window)
{
    int i, j;
    long offset;
    int temp;
    char far *cursor;
    char buf[100];
    char buf2[26];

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
