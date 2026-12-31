/* Database add pos. */

extern int DbError;  /* Database error shared across routines */
extern int far DbPosKey();
extern int far IxAdd();

/* Add database position. Calls DbPosKey and IxAdd. */
int far DbAddPos(long db, int record, long field)
{
    char buf[6];  /* Working buffer */

    DbPosKey(field, buf);
    if ((IxAdd(db, buf, 5, (long)record, 0)) != 1) {
        DbError = 9;
        return -1;
    }
    return 1;
}
