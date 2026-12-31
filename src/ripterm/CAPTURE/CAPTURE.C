/* Capture. */

extern long CaptureBuf;  /* Working buffer used by Capture */
extern char far *MenuItems;  /* Menu items shared across routines */
extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern long LogFile;  /* Log file shared across routines */
extern char CaptureTxtBlank[];  /* Display text for Capture */
extern char CaptureTxtCaptureTextWhatLog[];  /* Display text for Capture */
extern char CaptureTxtFilenamesCannotCon[];  /* Display text for Capture */
extern char CaptureTxtInvalidFilename[];  /* Display text for Capture */
extern char CaptureTxtText[];  /* Display text for Capture */
extern char CaptureTxtCannotOpenLogFile[];  /* Display text for Capture */
extern char CaptureData[];  /* Referenced by Capture */
extern char LogName[];  /* Shared by Capture and StatusText */
extern long far fopen();
extern int far strcpy();
extern long far strstr();
extern int far strupr();
extern int far DrawStatus();
extern int far CheckPath();
extern int far TrimRight();
extern int far TrimLeft();
extern int far fnsplit();
extern int far Message();
extern int far Prompt();

/* Local call target for BCC. The object joiner resolves PauseLog in its own module. */
int far PauseLog() { }

/* Handle capture. Uses PauseLog and DrawStatus. */
void far Capture(void)
{
    if (LogFile) {
        PauseLog(0);
    } else {
        strcpy(MessageBuf, CaptureBuf);
        for (;;) {
            if (!(Prompt(10, 50, MessageBuf, 60, CaptureTxtCaptureTextWhatLog,
                370))) {
                return;
            }
            TrimLeft(MessageBuf);
            TrimRight(MessageBuf);
            strupr(MessageBuf);
            if (strstr(MessageBuf, CaptureTxtBlank)) {
                Message(-1, CaptureTxtFilenamesCannotCon);
            } else {
                if (!(CheckPath(MessageBuf))) {
                    break;
                }
                Message(-1, CaptureTxtInvalidFilename);
            }
        }
        if (!(LogFile = fopen(MessageBuf, CaptureTxtText))) {
            Message(-1, CaptureTxtCannotOpenLogFile);
        } else {
            strcpy(CaptureBuf, MessageBuf);
            fnsplit(CaptureBuf, 0L, 0L, LogName, 0L);
            (*(long far *)(MenuItems + 72)) = CaptureData;
            DrawStatus();
        }
    }
}
