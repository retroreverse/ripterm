/* Last history line. */

extern char far *HistoryTail;  /* History tail shared across routines */

/* Handle last history line. Called by TermChar. */
void far LastHistoryLine(void)
{
    char far *line;  /* Current line */

    if (HistoryTail) {
        line = (*(char far * far *)(HistoryTail + 8));
        if ((*(int far *)(line + 2)) > 0) {
            (*(char far *)((*(char far * far *)(line + 4)) + (--(*(int far
                *)(line + 2))))) = 0;
        }
    }
}
