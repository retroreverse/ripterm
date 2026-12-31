/* Dial status. */

extern char DialStatusFlag[];  /* Referenced by DialStatus */
extern char DialFmtX[];  /* Format template for Dial */
extern char DialFmt03D[];  /* Format template for DialStatus */
extern char DialFmtD[];  /* Format template for Dial */
extern char DialPtr2[];  /* Shared by Dial and DialStatus */
extern long DialStatusPtr;  /* Referenced by DialStatus */
extern long DialValue17;  /* Shared by Dial and DialStatus */
extern int DialValue14;  /* Shared by Dial and DialStatus */
extern int DialValue13;  /* Shared by Dial and DialStatus */
extern char DialBuf[];  /* Working buffer used by Dial */
extern int DialY;  /* Dial y shared across routines */
extern int DialX;  /* Dial x shared across routines */
extern long DialValue10;  /* Shared by Dial and DialStatus */
extern long DialValue8;  /* Shared by Dial and DialStatus */
extern long far localtime();
extern int far setcolor();
extern int far setfillstyle();
extern int far strftime();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ShowMouse();
extern int far HideMouse();
extern long far Format();

/* Local call target for BCC. The object joiner resolves DialText in its own module. */
int far DialText() { }
/* Local call target for BCC. The object joiner resolves DialMessage in its own module. */
int far DialMessage() { }

/* Handle dial status. Uses HideMouse and ShowMouse. */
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
