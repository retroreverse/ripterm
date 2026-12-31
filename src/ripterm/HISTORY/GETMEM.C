/* Discard old lines if the heap is short. */

extern long HistoryHead;  /* History head shared across routines */
extern long far malloc();

/* Local call target for BCC. The object joiner resolves DropHistory in its own module. */
int far DropHistory() { }

/* Discard old lines if the heap is short. Calls DropHistory. */
long far GetMemory(int size)
{
    long block;  /* Result from malloc */
    int retry;  /* Retry */

    block = 0L;
    retry = 1;
    while (retry) {
        if ((block = malloc(size)) || !HistoryHead) {
            break;
        }
        DropHistory(1);  /* try again with one less line */
    }
    return block;
}
