/* Dial status. */

extern char DialStatusFlag[];
extern char DialFmtX[];
extern char DialFmt03D[];
extern char DialFmtD[];
extern char DialPtr2[];
extern long DialStatusPtr;
extern long DialValue17;
extern int DialValue14;
extern int DialValue13;
extern char DialBuf[];
extern int DialY;
extern int DialX;
extern long DialValue10;
extern long DialValue8;
extern long far localtime();
extern int far setcolor();
extern int far setfillstyle();
extern int far strftime();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ShowMouse();
extern int far HideMouse();
extern long far Format();

int far DialText() { }
int far DialMessage() { }

void far DialStatus(void)
{
    HideMouse();
    setfillstyle(1, 7);
    SystemFace();
    JustifyLeft();
    setcolor(1);
    DialText(DialX + 88, DialY + 16, DialX + 341, DialY + 28, DialValue10);
    DialText(DialX + 88, DialY + 34, DialX + 341, DialY + 46, DialValue8);
    DialStatusPtr = localtime(DialPtr2);
    strftime(DialBuf, 80, DialFmtX, DialStatusPtr);
    DialText(DialX + 88, DialY + 52, DialX + 156, DialY + 64, DialBuf);
    DialText(DialX + 419, DialY + 34, DialX + 462, DialY + 46,
        Format(DialFmt03D, DialValue13));
    strftime(DialBuf, 80, DialFmtX, DialValue17);
    DialText(DialX + 271, DialY + 52, DialX + 341, DialY + 64, DialBuf);
    DialText(DialX + 419, DialY + 52, DialX + 462, DialY + 64,
        Format(DialFmtD, DialValue14));
    DialMessage(DialStatusFlag);
    ShowMouse();
}
