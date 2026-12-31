/* Database best fit. */

extern char SizeTag;
extern int DbError;
extern int far DbUnpackSize();
extern int far IxReadKey();
extern int far IxLast();

int far DbBestFit(long db, long record, char far *field)
{
    long offset;
    char buf[10];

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
