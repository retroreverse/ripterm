/* Error display and exit prompt. */

extern int GraphicsMode;  /* Graphics mode shared across routines */
extern char ErrorBoxData[];  /* Referenced by ErrorBox */
extern char ErrorFmtS[];  /* Format template for ErrorBox */
extern char ErrorFmtC[];  /* Format template for ErrorBox */
extern char ErrorTxtError[];  /* Display text for ErrorBox */
extern char ErrorTxtText[];  /* Display text for ErrorBox */
extern char ErrorTxtHitAnyKeyQuit[];  /* Display text for ErrorBox */
extern char _streams[];  /* Streams shared across routines */
extern int far cprintf();
extern int far fprintf();
extern int far getch();
extern int far sprintf();
extern int far textcolor();
extern int far vsprintf();
extern int far Message();

/* Error display and exit prompt. Calls Message. */
void far ErrorBox(long data, int count)
{
    char far *cursor;  /* Current position */
    char buf[80];  /* Passed to sprintf */
    char buf2[80];  /* Passed to vsprintf */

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
