/* Database write header. */

extern int DbError;  /* Database error shared across routines */
extern long far lseek();
extern int far strlen();
extern int far write();

/* Write database header. Uses lseek and strlen. */
int far DbWriteHeader(int db, char far *record)
{
    int value;
    int temp;
    int temp2;

    temp = 0;
    if ((lseek(db, 4L, 0)) == (-1L)) {
    resume:;
        DbError = 7;
        return -1;
    }
    temp2 = 0;
    while ((*(long far *)record)) {
        if ((write(db, (*(long far *)record), (value = (strlen((*(long far
            *)record))) + 1))) != value) {
            goto resume;
        }
        temp += value;
        temp2++;
        (*(int *)(char *)&record) += 4;
    }
    if ((lseek(db, 0L, 0)) == (-1L) || (write(db, (char far *)&temp, 2)) != 2
        || (write(db, (char far *)&temp2, 2)) != 2) {
        goto resume;
    }
    return 1;
}
