/* Load directory. */

extern int FirstEntry;
extern char Marked[];
extern char TermTxt250[];
extern char PhoneMark[];
extern char TermTxtRiptermPho[];
extern char PhoneioData[];
extern char PhoneioTxtText[];
extern char PhoneioTxtPho[];
extern char PhoneioTxtLoadWhichDirectory[];
extern char PhoneioTxtRb[];
extern char PhoneioFmtSDoesNotExist[];
extern char PhoneioFmtFileSIsntDirectory[];
extern char PhoneioTxtRiptermPho[];
extern int far bar();
extern int far fclose();
extern long far filelength();
extern long far fopen();
extern int far setfillstyle();
extern int far setmem(char far *, int, char);
extern int far strcpy();
extern int far strupr();
extern int far CheckPath();
extern int far DefaultExt();
extern long far StripDir();
extern int far HideMouse();
extern int far Message();
extern int far Prompt();
extern int far ShowButton();
extern int far ShowRows();
extern int far LoadPage();
extern int far OpenDirectory();
extern int far CloseDirectory();

void far LoadDirectory(char far *window)
{
    int i;
    char far *cursor;
    char buf[66];

    (*(char *)buf) = 0;
    for (;;) {
        if (!(Prompt(50, 40, buf, 60, PhoneioTxtLoadWhichDirectory, 534))) {
            return;
        }
        strupr(buf);
        DefaultExt(buf, PhoneioTxtText, PhoneioTxtPho);
        if (CheckPath(buf)) {
            Message(-1, PhoneioData);
        } else {
            if (!(cursor = (char far *)fopen(buf, PhoneioTxtRb))) {
                Message(-1, PhoneioFmtSDoesNotExist, StripDir(buf));
            } else {
                if ((filelength((*(signed char far *)(cursor + 4)))) ==
                    10000L) {
                    break;
                }
                Message(-1, PhoneioFmtFileSIsntDirectory, StripDir(buf));
            }
        }
    }
    fclose(cursor);
    CloseDirectory();
    if ((OpenDirectory(buf)) == (-1)) {
        OpenDirectory(PhoneioTxtRiptermPho);
        strcpy(TermTxtRiptermPho, PhoneioTxtRiptermPho);
    } else {
        strcpy(TermTxtRiptermPho, buf);
    }
    setfillstyle(1, 7);
    bar((*(int far *)window) + 21, (*(int far *)(window + 2)) + 21, ((*(int
        far *)window) + (*(int far *)(window + 4))) - 21, (*(int far
        *)(window + 2)) + 29);
    HideMouse();
    ShowButton(window, 0, TermTxt250);
    FirstEntry = 0;
    setmem(Marked, 100, (char)0);
    i = 1;
    while (i <= 10) {
        PhoneMark[i * 56] = 0;
        i++;
    }
    LoadPage();
    ShowRows(window);
}
