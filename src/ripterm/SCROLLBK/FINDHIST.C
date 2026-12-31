/* Find history. */

extern char ScrollbkTxtSearchWhatText[];  /* Display text for FindHistory */
extern char ScrollbkTxtTextNotFound[];  /* Display text for FindAgain */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
extern int far strcpy();
extern int far Message();
extern int far Prompt();

/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }
/* Local call target for BCC. The object joiner resolves SearchHistory in its own module. */
long far SearchHistory() { }
/* Local call target for BCC. The object joiner resolves PositionHistory in its own
   module. */
int far PositionHistory() { }

/* Find history. Uses Prompt and DrawHistory. */
int far FindHistory(void)
{
    long node;  /* Result from SearchHistory */
    char text[82];  /* Passed to strcpy */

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
