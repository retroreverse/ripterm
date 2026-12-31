/* Database best fit. */

extern char SizeTag;  /* Size tag shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbUnpackSize();
extern int far IxReadKey();
extern int far IxLast();

/* Handle best fit in the record database. Uses IxLast and DbUnpackSize. */
int far DbBestFit(long db, long record, char far *field)
{
    long offset;  /* Displacement */
    char buf[10];  /* Passed to DbUnpackSize */

    if ((IxLast(db, (char far *)&offset)) == (-1)) {
        DbError = 9;
        return -1;
    }
    IxReadKey(db, buf, 10);
    if ((*(char *)buf) == SizeTag) {
        DbUnpackSize(buf, record);
        (*(long far *)field) = offset;
        return 1;
    }
    return 0;
}
