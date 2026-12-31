/* Database add key. */

extern long DbKeyBuf;
extern int DbKeyLimit;
extern int DbKeyLen;
extern int DbError;
extern int far DbPackKey();
extern int far IxAdd();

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
