/* Database drop pos. */

extern int DbError;  /* Database error shared across routines */
extern int far DbPosKey();
extern int far IxDelete();

/* Drop database position. Calls DbPosKey and IxDelete. */
int far DbDropPos(long db, int record, long field)
{
    char buf[6];  /* Working buffer */

    DbPosKey(field, buf);
    if ((IxDelete(db, buf, 5, (long)record)) == (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
