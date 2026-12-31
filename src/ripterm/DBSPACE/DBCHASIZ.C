/* Database change size. */

extern int DbError;  /* Database error shared across routines */
extern int far DbSizeKey();
extern int far IxChange();

/* Change database size. Calls DbSizeKey and IxChange. */
int far DbChangeSize(long db, int record, long field, int length, long pos)
{
    char buf[4];  /* Working buffer */
    char buf2[4];  /* Buffer 2 */

    DbSizeKey(record, buf);
    DbSizeKey(length, buf2);
    if ((IxChange(db, buf, 3, field, buf2, 3, pos, 1)) == (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
