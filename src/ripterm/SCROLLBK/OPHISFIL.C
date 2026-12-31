/* Open history file. */

extern long HistoryFile;
extern char ScrollbkTxtInvalidFilename[];
extern char ScrollbkTxtW[];
extern char ScrollbkFmtCannotOpenFileS[];
extern long far fopen();
extern int far CheckPath();
extern int far Message();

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
