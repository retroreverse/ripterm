/* Close history file. */

extern long HistoryFile;
extern int far fclose();

int far CloseHistoryFile(void)
{
    if (HistoryFile) {
        fclose(HistoryFile);
        HistoryFile = 0L;
        return 1;
    }
    return 0;
}
