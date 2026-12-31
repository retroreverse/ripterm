/* Discard old lines if the heap is short. */

extern long HistoryHead;
extern long far malloc();

int far DropHistory() { }

long far GetMemory(int size)
{
    long block;
    int retry;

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
