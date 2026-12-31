/* Echo output to the log and printer when enabled. */

extern long LogFile;
extern long TermoutValue;
extern char LogPaused;
extern int PrintEcho;
extern char TermoutTxtErrorWritingFile[];
extern int far fputc();
extern int far EchoPrinter();
extern int far Message();
extern int far PauseLog();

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
