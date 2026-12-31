/* Save page. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char ScrollbkTxtSaveScreenWhatFil[];  /* Display text for SavePage */
extern char ScrollbkFmtScreenAddedFileS[];  /* Format template for SavePage */
extern long HistoryPos;  /* History position shared across routines */
extern int far bioskey();
extern int far strupr();
extern int far TrimRight();
extern int far TrimLeft();
extern int far Message();
extern int far Prompt();
extern int far WriteHistoryChar();

/* Local call target for BCC. The object joiner resolves OpenHistoryFile in its own
   module. */
int far OpenHistoryFile() { }
/* Local call target for BCC. The object joiner resolves CloseHistoryFile in its own
   module. */
int far CloseHistoryFile() { }
/* Local call target for BCC. The object joiner resolves OutputHistory in its own module. */
int far OutputHistory() { }

/* Save page. Uses Prompt and CloseHistoryFile. */
void far SavePage(void)
{
    char path[62];  /* Passed to TrimLeft */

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
