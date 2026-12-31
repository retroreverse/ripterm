/* Database delete key. */

extern long DbKeyBuf;
extern int DbKeyLimit;
extern int DbKeyLen;
extern int DbError;
extern int far DbKeyType();
extern int far DbPackKey();
extern int far IxCurrent();
extern int far IxDelete();

int far DbDeleteKey(char far *db, long record, long field)
{
    int value;
    char buf[4];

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
