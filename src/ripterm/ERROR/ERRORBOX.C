/* Error display and exit prompt. */

extern int GraphicsMode;
extern char ErrorBoxData[];
extern char ErrorFmtS[];
extern char ErrorFmtC[];
extern char ErrorTxtError[];
extern char ErrorTxtText[];
extern char ErrorTxtHitAnyKeyQuit[];
extern char _streams[];
extern int far cprintf();
extern int far fprintf();
extern int far getch();
extern int far sprintf();
extern int far textcolor();
extern int far vsprintf();
extern int far Message();

void far ErrorBox(long data, int count)
{
    char far *cursor;
    char buf[80];
    char buf2[80];

    cursor = (char far *)&count;
    vsprintf(buf2, data, cursor);
    if (GraphicsMode) {
        sprintf(buf, ErrorBoxData, buf2);
        Message(300, ErrorFmtS, buf);
    } else {
        textcolor(12);
        fprintf((_streams + 40), ErrorFmtC, 7);
        cprintf(ErrorTxtError);
        textcolor(14);
        cprintf(ErrorFmtS, buf2);
        cprintf(ErrorTxtText);
        textcolor(7);
        cprintf(ErrorTxtHitAnyKeyQuit);
        getch();
        cprintf(ErrorTxtText);
    }
}
