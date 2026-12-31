/* Find history. */

extern char ScrollbkTxtSearchWhatText[];
extern char ScrollbkTxtTextNotFound[];
extern char far *WorkBuf;
extern int far strcpy();
extern int far Message();
extern int far Prompt();

int far DrawHistory() { }
long far SearchHistory() { }
int far PositionHistory() { }

int far FindHistory(void)
{
    long node;
    char text[82];

    strcpy(text, WorkBuf + 30000);
    if (Prompt(60, 60, WorkBuf + 30000, 60, ScrollbkTxtSearchWhatText, -1)) {
        node = SearchHistory(WorkBuf + 30000);
        if (!node) {
            Message(363, ScrollbkTxtTextNotFound);
            strcpy(WorkBuf + 30000, text);
            return 0;
        }
        PositionHistory(node);
        DrawHistory();
    } else {
        strcpy(WorkBuf + 30000, text);
    }
    return 1;
}
