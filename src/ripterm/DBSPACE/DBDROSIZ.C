/* Database drop size. */

extern int DbError;  /* Database error shared across routines */
extern int far DbSizeKey();
extern int far IxDelete();

/* Drop database size. Calls DbSizeKey and IxDelete. */
int far DbDropSize(long db, int record, long field)
{
    char buf[4];  /* Working buffer */

    DbSizeKey(record, buf);
    if ((IxDelete(db, buf, 3, field)) == (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
