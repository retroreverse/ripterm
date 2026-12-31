/* View history. */

extern long HistoryList;  /* History list shared across routines */
extern char ViewHistoryBuf[];  /* Working buffer used by ViewHistory */
extern int ViewLeft;  /* View left shared across routines */
extern int ViewTop;  /* View top shared across routines */
extern int ViewRight;  /* View right shared across routines */
extern int ViewBottom;  /* View bottom shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern int KeyScan;  /* Key scan shared across routines */
extern int KeyCode;  /* Key code shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bioskey();
extern int far clearviewport();
extern int far setactivepage();
extern int far setcolor();
extern int far setfillstyle();
extern int far setviewport();
extern int far setvisualpage();
extern int far KeyClick();
extern int far EscapeKey();
extern int far GetMouse();
extern int far ShowMouse();
extern int far HideMouse();
extern int far LeftButton();
extern int far MousePage();
extern int far DoDialog();
extern int far ShowButtons();
extern int far FreeImages();
extern int far ReadResources();

/* Local call target for BCC. The object joiner resolves HistoryBottom in its own module. */
int far HistoryBottom() { }
/* Local call target for BCC. The object joiner resolves HistoryTop in its own module. */
int far HistoryTop() { }
/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }
/* Local call target for BCC. The object joiner resolves HistoryBell in its own module. */
int far HistoryBell() { }
/* Local call target for BCC. The object joiner resolves SavePage in its own module. */
int far SavePage() { }
/* Local call target for BCC. The object joiner resolves SaveHistory in its own module. */
int far SaveHistory() { }
/* Local call target for BCC. The object joiner resolves FindHistory in its own module. */
int far FindHistory() { }
/* Local call target for BCC. The object joiner resolves FindAgain in its own module. */
int far FindAgain() { }
/* Local call target for BCC. The object joiner resolves PrintHistory in its own module. */
int far PrintHistory() { }
/* Local call target for BCC. The object joiner resolves HistoryEnd in its own module. */
int far HistoryEnd() { }
/* Local call target for BCC. The object joiner resolves HistoryHome in its own module. */
int far HistoryHome() { }
/* Local call target for BCC. The object joiner resolves HistoryPgDn in its own module. */
int far HistoryPgDn() { }
/* Local call target for BCC. The object joiner resolves HistoryPgUp in its own module. */
int far HistoryPgUp() { }
/* Local call target for BCC. The object joiner resolves HistoryNext in its own module. */
int far HistoryNext() { }
/* Local call target for BCC. The object joiner resolves HistoryPrev in its own module. */
int far HistoryPrev() { }
/* Local call target for BCC. The object joiner resolves ClearSearch in its own module. */
int far ClearSearch() { }

/* Handle view history. Uses ReadResources and FreeImages. */
void far ViewHistory(void)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;
    char buf[76];  /* Passed to ShowButtons */

    if (ViewBottom != MaxY || ViewTop || ViewLeft || ViewRight != MaxX) {
        setviewport((ViewLeft = 0), (ViewTop = 0), (ViewRight = MaxX),
            (ViewBottom = MaxY), 1);
    }
    temp3 = ReadResources();
    if (temp3 == 1) {
        HideMouse();
        ClearSearch();
        (*(int *)buf) = 0;
        (*(int *)(buf + 2)) = 0;
        (*(int *)(buf + 4)) = MaxX;
        (*(int *)(buf + 6)) = MaxY;
        setactivepage(1);
        clearviewport();
        setfillstyle(1, 7);
        ShowButtons(buf, 14, ViewHistoryBuf);
        setcolor(7);
        setvisualpage(1);
        MousePage(1);
        ShowMouse();
        if (((long)HistoryRows) < HistoryList) {
            HistoryBottom();
        } else {
            HistoryTop();
        }
        DrawHistory();
        while (!((GetMouse((char far *)&temp, (char far *)&temp2)) & 1)) {
            if (EscapeKey()) {
                goto resume2;
            }
            KeyScan = (KeyCode = bioskey(1)) >> 8;
            KeyCode = KeyCode & 255;
            if (KeyCode == 27) {
                bioskey(0);
                goto resume2;
            }
            if (KeyScan) {
                bioskey(0);
                if (KeyScan == 35 || KeyScan == 59) {
                    goto doHistoryBell;
                }
                if (KeyScan == 47) {
                    goto doSavePage;
                }
                if (KeyScan == 17) {
                    goto doSaveHistory;
                }
                if (KeyScan == 31) {
                    goto doFindHistory;
                }
                if (KeyScan == 30) {
                    goto doFindAgain;
                }
                if (KeyScan == 25) {
                    goto doPrintHistory;
                }
                if (KeyScan == 16) {
                    goto resume2;
                }
                if (KeyScan == 79) {
                    goto doHistoryEnd;
                }
                if (KeyScan == 71) {
                    goto doHistoryHome;
                }
                if (KeyScan == 81) {
                    goto doHistoryPgDn;
                }
                if (KeyScan == 73) {
                    goto doHistoryPgUp;
                }
                if (KeyScan == 80) {
                    goto doHistoryNext;
                }
                if (KeyScan == 72) {
                    HistoryPrev();
                    continue;
                }
                KeyClick();
                continue;
            }
            if (KeyCode) {
                bioskey(0);
                KeyClick();
            }
        resume:;
        }
        temp4 = DoDialog(buf, temp, temp2, 14, ViewHistoryBuf);
        switch (temp4) {
        case 1:
        doHistoryBell:;
            HistoryBell();
            goto resume;
        case 2:
        doSavePage:;
            SavePage();
            goto resume;
        case 3:
        doSaveHistory:;
            SaveHistory();
            goto resume;
        case 4:
        doFindHistory:;
            FindHistory();
            goto resume;
        case 5:
        doFindAgain:;
            FindAgain();
            goto resume;
        case 6:
        doPrintHistory:;
            PrintHistory();
            goto resume;
        case 8:
        doHistoryEnd:;
            HistoryEnd();
            goto resume;
        case 9:
        doHistoryHome:;
            HistoryHome();
            goto resume;
        case 10:
        doHistoryPgDn:;
            HistoryPgDn();
            goto resume;
        case 11:
        doHistoryPgUp:;
            HistoryPgUp();
            goto resume;
        case 12:
        doHistoryNext:;
            HistoryNext();
            goto resume;
        case 13:
            HistoryPrev();
            goto resume;
        case 7:
        resume2:;
            do {
            } while (LeftButton());
            break;
        default:
            goto resume;
        }
        HideMouse();
        setvisualpage(0);
        setactivepage(0);
        MousePage(0);
        ShowMouse();
        FreeImages();
    }
}
