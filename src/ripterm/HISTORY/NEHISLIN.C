/* New history line. */

extern char HistoryList[];  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int far farfree();
extern int far HistorySize();
extern long far ListAdd();

/* Local call target for BCC. The object joiner resolves DropHistory in its own module. */
int far DropHistory() { }
/* Local call target for BCC. The object joiner resolves GetMemory in its own module. */
long far GetMemory() { }

/* Determine the new history line. Uses DropHistory and HistorySize. */
int far NewHistoryLine(void)
{
    int i;
    char far *line;  /* Result from GetMemory */
    char far *node;  /* Result from GetMemory */

    i = 1;
    for (;;) {
        DropHistory(0);
        DropHistory(0);
        DropHistory(0);
        if (!(line = (char far *)GetMemory(8))) {
            if (!HistoryHead) {
                i = 0;
                break;
            }
            DropHistory(1);
        } else {
            if ((node = (char far *)GetMemory(11))) {
                (*(int far *)line) = 10;
                (*(int far *)(line + 2)) = 0;
                (*(char far *)node) = 0;
                (*(long far *)(line + 4)) = (*(long *)&node);
                if (!(ListAdd(HistoryList, (int)(*(long *)&line), (*(int
                    *)((char *)&line + 2))))) {
                    farfree(line);
                    farfree(node);
                    i = 0;
                    break;
                }
                if (!(*(long *)HistoryList)) {
                    farfree(line);
                    farfree(node);
                    i = 0;
                    break;
                }
                HistorySize(31L);
                break;
            }
            if (!(*(long *)HistoryList)) {
                farfree(line);
                break;
            }
            DropHistory(1);
        }
    }
    return i;
}
