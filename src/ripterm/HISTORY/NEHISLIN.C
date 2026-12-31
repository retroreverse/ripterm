/* New history line. */

extern char HistoryList[];
extern long HistoryHead;
extern int far farfree();
extern int far HistorySize();
extern long far ListAdd();

int far DropHistory() { }
long far GetMemory() { }

int far NewHistoryLine(void)
{
    int i;
    char far *line;
    char far *node;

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
