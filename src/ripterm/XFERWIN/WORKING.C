/* Center the protocol name in the transfer window. */

extern char XferwinFmtWorkingS[];  /* Format template for Working */
extern char XferwinTxtWorking[];  /* Display text for Working */
extern int far bar();
extern int far setcolor();
extern int far setfillstyle();
extern int far sprintf();
extern int far textwidth();
extern int far JustifyLeft();
extern int far SystemFace();
extern int far ColorText();

/* Center the protocol name in the transfer window. Uses SystemFace and ColorText. */
void far Working(char far *window, int protocol, char far *name)
{
    int y, x;
    int length;  /* Result from textwidth */
    char buf[128];  /* Passed to sprintf */

    if (protocol >= 5) {
        y = 17;
    } else {
        y = 22;
    }
    setfillstyle(1, 7);
    bar((*(int far *)window) + 10, ((*(int far *)(window + 2)) + y) - 1,
        ((*(int far *)window) + (*(int far *)(window + 4))) - 11, ((*(int far
        *)(window + 2)) + y) + 10);
    SystemFace();
    JustifyLeft();
    if (name && (*(char far *)name) != 0) {
        sprintf(buf, XferwinFmtWorkingS, name);
    } else {
        sprintf(buf, XferwinTxtWorking);
    }
    length = textwidth(buf);
    x = ((*(int far *)(window + 4)) - length) / 2;
    ColorText(0, (*(int far *)window) + x, (*(int far *)(window + 2)) + y,
        buf);
    ColorText(14, ((*(int far *)window) + x) - 1, ((*(int far *)(window + 2))
        + y) - 1, buf);
    setcolor(0);
}
