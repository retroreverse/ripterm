/* Close history file. */

extern long HistoryFile;  /* History file shared across routines */
extern int far fclose();

/* Close history file. Calls fclose. */
int far CloseHistoryFile(void)
{
    if (HistoryFile) {
        fclose(HistoryFile);
        HistoryFile = 0L;
        return 1;
    }
    return 0;
}
