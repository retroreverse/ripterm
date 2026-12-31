/* Database delete key. */

extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbKeyLen;  /* Database key length shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbKeyType();
extern int far DbPackKey();
extern int far IxCurrent();
extern int far IxDelete();

/* Delete database key. Uses DbPackKey and DbKeyType. */
int far DbDeleteKey(char far *db, long record, long field)
{
    int value;  /* Result from IxCurrent */
    char buf[4];  /* Working buffer */

    if ((DbKeyLen = DbPackKey(db, record, DbKeyBuf, DbKeyLimit)) == (-1)) {
        return -1;
    }
    if ((IxDelete((*(long far *)(db + 10)), DbKeyBuf, DbKeyLen, field)) != 1) {
        DbError = 9;
        return -1;
    }
    if ((value = IxCurrent((*(long far *)(db + 10)), buf)) != 1) {
        if (value == (-2) || value == (-3)) {
            (*(int far *)(db + 24)) = value;
        }
    } else {
        value = DbKeyType((*(long far *)(db + 10)), (*(int far *)(db + 4)));
        if (value == 1) {
            (*(int far *)(db + 24)) = 1;
        } else {
            if (!value) {
                (*(int far *)(db + 24)) = -3;
            }
        }
    }
    return 1;
}
