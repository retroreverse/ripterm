/* List variables. */

extern long VariableList;  /* Shared by LookupVar and ListVariables */
extern long VarFile;  /* Variable file shared across routines */
extern long VarRecord;  /* Variable record shared across routines */
extern char VarListEnd;  /* Shared by ListVariables and ShowVariables */
extern char VardbFmt12S5050S[];  /* Format template for ListVariables */
extern char VardbFmtErrorReadingDataba[];  /* Format template for ListVariables */
extern char VardbTxtText[];  /* Display text for ListVariables */
extern char VardbTxtNoVariablesDefined[];  /* Display text for ListVariables */
extern int far sprintf();
extern int far SendString();
extern int far TrimRight();
extern long far Format();
extern int far DbNext();
extern int far DbFirst();
extern int far DbRead();

/* List variables. Uses SendString and DbNext. */
void far ListVariables(void)
{
    char far *cursor;  /* Current position */
    char far *cursor2;  /* Cursor 2 */
    long offset;  /* Displacement */
    char buf[256];  /* Working buffer */
    char buf2[16];  /* Buffer 2 */
    char buf3[256];  /* Passed to sprintf */

    offset = 0L;
    cursor = (*(char far * *)&VariableList);
    while (cursor) {
        cursor2 = (*(char far * far *)(cursor + 8));
        sprintf(buf3, VardbFmt12S5050S, (*(long far *)cursor2), (*(long far
            *)(cursor2 + 4)));
        SendString(buf3);
        cursor = (*(char far * far *)cursor);
    }
    if ((DbFirst(VarFile, VarRecord)) == 1) {
        do {
            if ((DbRead(VarFile, VarRecord, buf2, buf, 256)) != 1) {
                SendString(Format(VardbFmtErrorReadingDataba, offset));
                return;
            }
            VarListEnd = 1;
            TrimRight((*(long *)(buf2 + 8)));
            sprintf(buf3, VardbFmt12S5050S, (*(long *)buf2), (*(long *)(buf2
                + 8)));
            SendString(buf3);
            VarListEnd = 0;
            offset += 1L;
        } while ((DbNext(VarFile, VarRecord)) == 1);
    } else {
        VarListEnd = 1;
        SendString(VardbTxtText);
        SendString(VardbTxtNoVariablesDefined);
        SendString(VardbTxtText);
        VarListEnd = 0;
    }
}
