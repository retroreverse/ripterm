/* Capture. */

extern long CaptureBuf;
extern char far *MenuItems;
extern long MessageBuf;
extern long LogFile;
extern char CaptureTxtBlank[];
extern char CaptureTxtCaptureTextWhatLog[];
extern char CaptureTxtFilenamesCannotCon[];
extern char CaptureTxtInvalidFilename[];
extern char CaptureTxtText[];
extern char CaptureTxtCannotOpenLogFile[];
extern char CaptureData[];
extern char LogName[];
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

int far PauseLog() { }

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
