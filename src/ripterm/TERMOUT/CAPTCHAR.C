/* Echo output to the log and printer when enabled. */

extern long LogFile;  /* Log file shared across routines */
extern long TermoutValue;  /* Shared by PauseLog and CaptureChar */
extern char LogPaused;  /* Log paused shared across routines */
extern int PrintEcho;  /* Print echo shared across routines */
extern char TermoutTxtErrorWritingFile[];  /* Display text for CaptureChar */
extern int far fputc();
extern int far EchoPrinter();
extern int far Message();
extern int far PauseLog();

/* Echo output to the log and printer when enabled. Uses EchoPrinter and PauseLog. */
void far CaptureChar(int ch)
{
    if (PrintEcho) {
        EchoPrinter(ch);
    }
    if (ch > 0 && LogFile && !LogPaused) {
        if ((fputc(ch, LogFile)) == (-1)) {
            Message(-1, TermoutTxtErrorWritingFile);
            PauseLog(1);
        }
        TermoutValue += 1L;
    }
}
