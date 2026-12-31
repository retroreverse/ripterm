/* Database change pos. */

extern int DbError;  /* Database error shared across routines */
extern int far DbPosKey();
extern int far IxChange();

/* Change database position. Calls DbPosKey and IxChange. */
int far DbChangePos(long db, int record, long field, int length, long pos)
{
    char buf[6];  /* Working buffer */
    char buf2[6];  /* Buffer 2 */

    DbPosKey(field, buf);
    DbPosKey(pos, buf2);
    if ((IxChange(db, buf, 5, (long)record, buf2, 5, (long)length, 1)) ==
        (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
