/* Close terminal. */

extern char far *ComPort;  /* Com port shared across routines */
extern char LeaveDtr;  /* Leave DTR shared across routines */
extern int GraphicsMode;  /* Graphics mode shared across routines */
extern long LogFile;  /* Log file shared across routines */
extern char ShellFlag;  /* Shell flag shared across routines */
extern int PhoneEdValue;  /* Phone ed value shared across routines */
extern char ExitTxtText[];  /* Display text for CloseTerminal */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far clearviewport();
extern int far closegraph();
extern int far cprintf();
extern int far setviewport();
extern int far textbackground();
extern int far textcolor();
extern int far CleanTemp();
extern int far PauseLog();
extern int far SetPortMode();
extern int far ResetPortMode();

/* Close terminal. Uses CleanTemp and SetPortMode. */
void far CloseTerminal(void)
{
    CleanTemp();
    if (LogFile) {
        PauseLog(1);
    }
    if (ShellFlag != 0 && ComPort) {
        if (!PhoneEdValue) {
            if (LeaveDtr != 0) {
                ResetPortMode();
                ((int (far *)())(*(long far *)(ComPort + 50)))(ComPort, 0);
            } else {
                SetPortMode();
            }
        }
        if ((((int (far *)())(*(long far *)(ComPort + 30)))(ComPort)) >= 0) {
            ComPort = (char far *)0L;
        }
    }
    if (GraphicsMode) {
        setviewport(0, 0, MaxX, MaxY, 1);
        clearviewport();
        closegraph();
        GraphicsMode = 0;
    }
    textbackground(0);
    textcolor(7);
    cprintf(ExitTxtText);
}
