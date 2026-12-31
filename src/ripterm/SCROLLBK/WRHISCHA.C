/* Write history char. */

extern long HistoryFile;
extern char ScrollbkTxtErrorWritingFile[];
extern int far fputc();
extern int far Message();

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
