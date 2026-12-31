/* Open history file. */

extern long HistoryFile;  /* History file shared across routines */
extern char ScrollbkTxtInvalidFilename[];  /* Display text for OpenHistoryFile */
extern char ScrollbkTxtW[];  /* Display text for OpenHistoryFile */
extern char ScrollbkFmtCannotOpenFileS[];  /* Format template for OpenHistoryFile */
extern long far fopen();
extern int far CheckPath();
extern int far Message();

/* Open history file. Calls CheckPath and Message. */
int far OpenHistoryFile(long path)
{
    if (CheckPath(path)) {
        Message(-1, ScrollbkTxtInvalidFilename);
        return 0;
    }
    if (!(HistoryFile = fopen(path, ScrollbkTxtW))) {
        Message(-1, ScrollbkFmtCannotOpenFileS, path);
        return 0;
    }
    return 1;
}
