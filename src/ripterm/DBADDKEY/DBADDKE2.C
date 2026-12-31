/* Database add key. */

extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbKeyLen;  /* Database key length shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbPackKey();
extern int far IxAdd();

/* Add database key. Calls DbPackKey and IxAdd. */
int far DbAddKey(char far *db, long record, long field)
{
    if ((DbKeyLen = DbPackKey(db, record, DbKeyBuf, DbKeyLimit)) == (-1)) {
        return -1;
    }
    if ((IxAdd((*(long far *)(db + 10)), DbKeyBuf, DbKeyLen, field, 1)) ==
        (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
