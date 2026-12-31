/* Local RIP file playback. */

extern int RipFile;  /* RIP file shared across routines */
extern long RipBuffer;  /* RIP buffer shared across routines */
extern int RipLength;  /* RIP length shared across routines */
extern unsigned char ReplyState;  /* Reply state shared across routines */
extern int MouseDelay;  /* Mouse delay shared across routines */
extern char KeyCode[];  /* Key code shared across routines */
extern int far close();
extern long far filelength();
extern int far movmem();
extern int far open();
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern long far strupr();
extern int far Thump();
extern int far ClearRip();
extern int far TermChar(char);
extern int far RipInput(char);
extern int far CheckPath();
extern long far FindIcon();
extern long far StripDir();
extern int far read();

/* Play RIP. Uses CheckPath and TermChar. */
void far PlayRip(long text, int count)
{
    int value, j;
    long offset;  /* Result from FindIcon */
    int temp;
    int temp2;
    int temp3;
    int temp4;
    long offset2;  /* Offset 2 */
    long offset3;  /* Offset 3 */
    long offset4;  /* Result from filelength */
    char buf[256];  /* Working buffer */
    char buf2[80];  /* Passed to setmem */

    if (count) ;
    if (!(CheckPath(text))) {
        offset = FindIcon(StripDir(strupr(text)));
        if ((temp = open(offset, -32767, 256)) != (-1)) {
            if (RipLength > 0) {
                setmem(buf2, 80, (char)0);
                movmem(RipBuffer, buf2, (RipLength > 79 ? 79 : RipLength));
                temp3 = RipLength;
            } else {
                temp3 = 0;
                (*(char *)buf2) = 0;
            }
            temp4 = ReplyState;
            ReplyState = 10;
            ClearRip();
            offset4 = filelength(temp);
            offset2 = ((offset4 / 256L) + 1L);
            temp2 = (int)(offset4 % 256L);
            offset3 = 0L;
            for (; offset3 < offset2; offset3 += 1L) {
                if (offset2 == 1L || (offset2 + (-1L)) == offset3) {
                    value = temp2;
                } else {
                    value = 256;
                }
                if (value <= 0) {
                    break;
                }
                if ((read(temp, buf, value)) == (-1)) {
                    Thump();
                    break;
                }
                j = 0;
                for (; j < value; j++) {
                    if ((*(char *)&buf[j]) != 26 && (*(char *)&buf[j]) != 0) {
                        if (!(RipInput((*(char *)&buf[j])))) {
                            if (!RipFile || ((*(int *)KeyCode) != 10 &&
                                (*(int *)KeyCode) != 11 && (*(int *)KeyCode)
                                > 0)) {
                                TermChar((*(char *)KeyCode));
                            }
                            RipFile = 0;
                        }
                        MouseDelay = 0;
                    }
                }
            }
            close(temp);
            ClearRip();
            RipLength = temp3;
            strcpy(RipBuffer, buf2);
            RipFile = 1;
            ReplyState = (*(char *)(char *)&temp4);
        }
    }
}
