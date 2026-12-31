/* Database add size. */

extern int DbError;  /* Database error shared across routines */
extern int far DbSizeKey();
extern int far IxAdd();

/* Add database size. Calls DbSizeKey and IxAdd. */
int far DbAddSize(long db, int record, long field)
{
    char buf[4];  /* Working buffer */

    DbSizeKey(record, buf);
    if ((IxAdd(db, buf, 3, field, 1)) != 1) {
        DbError = 9;
        return -1;
    }
    return 1;
}
