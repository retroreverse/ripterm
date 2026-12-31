/* Database store. */

extern int DbError;
extern int far farfree();
extern long far malloc();
extern int far DbWriteData();
extern int far DbLengths();
extern int far DbTotal();
extern long far DbAlloc();

int far DbStore(char far *db, long record, char far *field)
{
    int result;
    int temp;
    long offset;
    long offset2;

    if (!(offset2 = malloc((*(int far *)(db + 10)) << 2))) {
        DbError = 5;
        return -1;
    }
    DbLengths(record, (*(int far *)(db + 10)), offset2);
    temp = DbTotal(offset2, (*(int far *)(db + 10)));
    result = 1;
    if (!(offset = DbAlloc(db, (char far *)&temp)) || (DbWriteData((*(int far
        *)(db + 8)), offset, temp, (*(int far *)(db + 10)), record, offset2))
        != 1) {
        result = -1;
    } else {
        (*(long far *)field) = offset;
    }
    farfree(offset2);
    return result;
}
