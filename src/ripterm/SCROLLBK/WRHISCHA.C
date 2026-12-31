/* Write history char. */

extern long HistoryFile;  /* History file shared across routines */
extern char ScrollbkTxtErrorWritingFile[];  /* Display text for WriteHistoryChar */
extern int far fputc();
extern int far Message();

/* Write history character. Calls Message. */
int far WriteHistoryChar(int ch)
{
    if (!HistoryFile) {
        return 0;
    }
    if ((fputc(ch, HistoryFile)) == (-1)) {
        Message(-1, ScrollbkTxtErrorWritingFile);
        return 0;
    }
    return 1;
}
