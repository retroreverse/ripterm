/* Last history line. */

extern char far *HistoryTail;

void far LastHistoryLine(void)
{
    char far *line;

    if (HistoryTail) {
        line = (*(char far * far *)(HistoryTail + 8));
        if ((*(int far *)(line + 2)) > 0) {
            (*(char far *)((*(char far * far *)(line + 4)) + (--(*(int far
                *)(line + 2))))) = 0;
        }
    }
}
