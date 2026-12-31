/* Pause, resume or close the session log. */

extern int CaptureBuf, CaptureSeg;  /* Used together in PauseLog */
extern char far *MenuItems;  /* Menu items shared across routines */
extern int GraphicsMode;  /* Graphics mode shared across routines */
extern int LogFile, LogFileSeg;  /* Used together in PauseLog */
extern int TermoutValue, PauseLogValue;  /* Used together in PauseLog */
extern char LogPaused;  /* Log paused shared across routines */
extern char CaptureTxtResumeSessionLoggi[];  /* Display text for PauseLog */
extern char PauseLogData[];  /* Referenced by PauseLog */
extern char CaptureTxtClose[];  /* Display text for PauseLog */
extern char CaptureTxtPauseSessionLoggin[];  /* Display text for PauseLog */
extern char CaptureTxtPause[];  /* Display text for PauseLog */
extern char CaptureTxtClose2[];  /* Display text for PauseLog */
extern char CaptureFmtLogClosedLdBytesWr[];  /* Format template for PauseLog */
extern char CaptureTxtOpenLogFileAltL[];  /* Display text for PauseLog */
extern int far fclose();
extern int far sleep();
extern int far DrawStatus();
extern long far Format();
extern int far Question();
extern long far Notice();
extern int far CloseWindow();

/* Pause, resume or close the session log. Uses Question and DrawStatus. */
void far PauseLog(int closing)
{
    int choice;  /* Result from Question */
    long window;  /* Result from Notice */

    window = 0L;
    if (LogFile | LogFileSeg) {
        if (!closing && GraphicsMode) {
            if (LogPaused != 0) {
                choice =
                    Question(38, 60, CaptureTxtResumeSessionLoggi,
                             PauseLogData, CaptureTxtClose, 19, 46, 0, 537);
                if (choice == -1) {
                    return;
                }
                LogPaused = 0;
                if (!choice)
                    return;
            } else {
                choice = Question(38, 60, CaptureTxtPauseSessionLoggin,
                                  CaptureTxtPause, CaptureTxtClose2, 25, 46, 1,
                                  538);
                if (choice == -1) {
                    return;
                }
                if (!choice) {
                    LogPaused = 1;
                    return;
                }
            }
        }
        if (GraphicsMode) {
            window = Notice(7, 7, 1, 1, 129, 100,
                            Format(CaptureFmtLogClosedLdBytesWr, TermoutValue,
                                   PauseLogValue),
                            CaptureBuf, CaptureSeg);
        }
        fclose(LogFile, LogFileSeg);
        LogFileSeg = 0;
        LogFile = 0;
        PauseLogValue = 0;
        TermoutValue = 0;
        LogPaused = 0;
        if (window) {
            sleep(2);
            CloseWindow(window);
        }
        DrawStatus();
    }
    (*(long far *)(MenuItems + 72)) = CaptureTxtOpenLogFileAltL;
}
