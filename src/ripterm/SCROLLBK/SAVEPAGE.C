/* Save page. */

extern long HistoryList;
extern int HistoryRows;
extern char ScrollbkTxtSaveScreenWhatFil[];
extern char ScrollbkFmtScreenAddedFileS[];
extern long HistoryPos;
extern int far bioskey();
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();
extern int far WriteHistoryChar();

int far OpenHistoryFile() { }
int far CloseHistoryFile() { }
int far OutputHistory() { }

void far SavePage(void)
{
    char path[62];

    if (HistoryList) {
        (*(char *)path) = 0;
        if (Prompt(50, 40, path, 60, ScrollbkTxtSaveScreenWhatFil, -1)) {
            TrimLeft(path);
            TrimRight(path);
            strupr(path);
            if ((*(char *)path) != 0 && OpenHistoryFile(path)) {
                while (bioskey(1)) {
                    bioskey(0);
                }
                if (OutputHistory(WriteHistoryChar, HistoryPos,
                    (long)HistoryRows)) {
                    Message(-1, ScrollbkFmtScreenAddedFileS, path);
                }
                CloseHistoryFile();
            }
        }
    }
}
