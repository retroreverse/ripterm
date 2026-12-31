/* Load directory. */

extern int FirstEntry;  /* First entry shared across routines */
extern char Marked[];  /* Marked shared across routines */
extern char TermTxt250[];  /* Display text for EditEntries */
extern char PhoneMark[];  /* Phone mark shared across routines */
extern char TermTxtRiptermPho[];  /* Display text for ParseArgs */
extern char PhoneioData[];  /* Phoneio data shared across routines */
extern char PhoneioTxtText[];  /* Display text for CopyEntries */
extern char PhoneioTxtPho[];  /* Display text for CopyEntries */
extern char PhoneioTxtLoadWhichDirectory[];  /* Display text for LoadDirectory */
extern char PhoneioTxtRb[];  /* Display text for LoadDirectory */
extern char PhoneioFmtSDoesNotExist[];  /* Format template for LoadDirectory */
extern char PhoneioFmtFileSIsntDirectory[];  /* Format template for LoadDirectory */
extern char PhoneioTxtRiptermPho[];  /* Display text for LoadDirectory */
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

/* Load directory. Uses Prompt and ShowRows. */
void far LoadDirectory(char far *window)
{
    int i;
    char far *cursor;  /* Result from fopen */
    char buf[66];  /* Passed to strupr */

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
