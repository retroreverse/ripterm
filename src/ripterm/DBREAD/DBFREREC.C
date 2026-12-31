/* Database free record. */

extern int far farfree();

/* Free database record. Calls farfree. */
int far DbFreeRecord(char far *record)
{
    if ((*(long far *)(record + 6))) {
        farfree((*(long far *)(record + 6)));
        (*(long far *)(record + 6)) = 0L;
    }
    if ((*(long far *)record)) {
        farfree((*(long far *)record));
        (*(long far *)record) = 0L;
    }
    return 1;
}
