/* Save history. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern char ScrollbkTxtSaveScrollbackWha[];  /* Display text for SaveHistory */
extern char ScrollbkTxtSavingScrollbackB[];  /* Display text for SaveHistory */
extern char ScrollbkTxtOneMomentPlease[];  /* Display text for PrintHistory */
extern char ScrollbkFmtScrollbackAddedFi[];  /* Format template for SaveHistory */
extern int far bioskey();
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();
extern long far Notice();
extern int far CloseWindow();
extern int far WriteHistoryChar();

/* Local call target for BCC. The object joiner resolves OpenHistoryFile in its own
   module. */
int far OpenHistoryFile() { }
/* Local call target for BCC. The object joiner resolves CloseHistoryFile in its own
   module. */
int far CloseHistoryFile() { }
/* Local call target for BCC. The object joiner resolves OutputHistory in its own module. */
int far OutputHistory() { }

/* Save history. Uses Prompt and CloseHistoryFile. */
void far SaveHistory(void)
{
    long window;  /* Result from Notice */
    char path[62];  /* Passed to TrimLeft */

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
