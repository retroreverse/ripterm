/* Close terminal. */

extern char far *ComPort;
extern char LeaveDtr;
extern int GraphicsMode;
extern long LogFile;
extern char ShellFlag;
extern int PhoneEdValue;
extern char ExitTxtText[];
extern int MaxY;
extern int MaxX;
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
