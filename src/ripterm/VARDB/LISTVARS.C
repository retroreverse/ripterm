/* List variables. */

extern long VariableList;
extern long VarFile;
extern long VarRecord;
extern char VarListEnd;
extern char VardbFmt12S5050S[];
extern char VardbFmtErrorReadingDataba[];
extern char VardbTxtText[];
extern char VardbTxtNoVariablesDefined[];
extern int far sprintf();
extern int far SendString();
extern int far TrimRight();
extern long far Format();
extern int far DbNext();
extern int far DbFirst();
extern int far DbRead();

void far ListVariables(void)
{
    char far *cursor;
    char far *cursor2;
    long offset;
    char buf[256];
    char buf2[16];
    char buf3[256];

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
