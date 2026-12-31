/* Pause, resume or close the session log. */

extern int CaptureBuf, CaptureSeg;
extern char far *MenuItems;
extern int GraphicsMode;
extern int LogFile, LogFileSeg;
extern int TermoutValue, PauseLogValue;
extern char LogPaused;
extern char CaptureTxtResumeSessionLoggi[];
extern char PauseLogData[];
extern char CaptureTxtClose[];
extern char CaptureTxtPauseSessionLoggin[];
extern char CaptureTxtPause[];
extern char CaptureTxtClose2[];
extern char CaptureFmtLogClosedLdBytesWr[];
extern char CaptureTxtOpenLogFileAltL[];
extern int far fclose();
extern int far sleep();
extern int far DrawStatus();
extern long far Format();
extern int far Question();
extern long far Notice();
extern int far CloseWindow();

void far PauseLog(int closing)
{
    int choice;
    long window;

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
