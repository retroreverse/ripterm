/* Store a record length followed by its fields. */

extern int DbError;  /* Database error shared across routines */
extern int far write();
extern int far DbWriteSize();

/* Store a record length followed by its fields. Calls DbWriteSize. */
int far DbWriteData(int handle, long position, int size, int count, char far
    *fields, char far *lengths)
{
    int i;

    if ((DbWriteSize(handle, position, size)) == (-1)) {
        return -1;
    }
    i = 0;
    while (i < count) {
        if ((write(handle, (*(long far *)(fields + (i << 2))), (*(int far
            *)(lengths + (i << 1))))) != (*(int far *)(lengths + (i << 1)))) {
            DbError = 7;
            return -1;
        }
        i++;
    }
    return 1;
}
