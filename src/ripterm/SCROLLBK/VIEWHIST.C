/* View history. */

extern long HistoryList;
extern char ViewHistoryBuf[];
extern int ViewLeft;
extern int ViewTop;
extern int ViewRight;
extern int ViewBottom;
extern int HistoryRows;
extern int KeyScan;
extern int KeyCode;
extern int MaxY;
extern int MaxX;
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

int far HistoryBottom() { }
int far HistoryTop() { }
int far DrawHistory() { }
int far HistoryBell() { }
int far SavePage() { }
int far SaveHistory() { }
int far FindHistory() { }
int far FindAgain() { }
int far PrintHistory() { }
int far HistoryEnd() { }
int far HistoryHome() { }
int far HistoryPgDn() { }
int far HistoryPgUp() { }
int far HistoryNext() { }
int far HistoryPrev() { }
int far ClearSearch() { }

void far ViewHistory(void)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;
    char buf[76];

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
