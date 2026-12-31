/* Database resize. */

extern int DbError;  /* Database error shared across routines */
extern int far farfree();
extern long far malloc();
extern int far DbRewrite();
extern int far DbRelease();
extern int far DbStore();
extern int far DbLengths();
extern int far DbTotal();

/* Resize database. Uses DbLengths and DbRelease. */
int far DbResize(char far *db, char far *record, long field, long length,
    char far *pos)
{
    int value, result;  /* Result from DbTotal, Result from DbRewrite */
    long offset;  /* Result from malloc */

    offset = malloc((*(int far *)(db + 10)) << 2);
    if (!offset) {
        DbError = 5;
        return -1;
    }
    DbLengths(length, (*(int far *)(db + 10)), offset);
    value = DbTotal(offset, (*(int far *)(db + 10)));
    if ((*(int far *)(record + 4)) >= value) {
        result = DbRewrite(db, length, offset, field, value, (*(int far
            *)(record + 4)));
        if (result == 1) {
            (*(long far *)pos) = field;
        }
    } else {
        result = DbStore(db, length, pos);
        if (result == 1) {
            DbRelease(db, field, (*(int far *)(record + 4)));
        }
    }
    farfree(offset);
    return result;
}
