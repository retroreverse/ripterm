/* Save history. */

extern long HistoryList;
extern long HistoryHead;
extern char ScrollbkTxtSaveScrollbackWha[];
extern char ScrollbkTxtSavingScrollbackB[];
extern char ScrollbkTxtOneMomentPlease[];
extern char ScrollbkFmtScrollbackAddedFi[];
extern int far bioskey();
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far WriteHistoryChar();

int far OpenHistoryFile() { }
int far CloseHistoryFile() { }
int far OutputHistory() { }

void far SaveHistory(void)
{
    long window;
    char path[62];

    if (HistoryList) {
        (*(char *)path) = 0;
        if (Prompt(50, 40, path, 60, ScrollbkTxtSaveScrollbackWha, -1)) {
            TrimLeft(path);
            TrimRight(path);
            strupr(path);
            if ((*(char *)path) != 0 && OpenHistoryFile(path)) {
                window = Notice(0, 7, 0, 1, 60, 60,
                    ScrollbkTxtSavingScrollbackB, ScrollbkTxtOneMomentPlease);
                while (bioskey(1)) {
                    bioskey(0);
                }
                if (OutputHistory(WriteHistoryChar, HistoryHead,
                    HistoryList)) {
                    if (window) {
                        CloseWindow(window);
                    }
                    Message(-1, ScrollbkFmtScrollbackAddedFi, path);
                } else {
                    if (window) {
                        CloseWindow(window);
                    }
                }
                CloseHistoryFile();
            }
        }
    }
}
