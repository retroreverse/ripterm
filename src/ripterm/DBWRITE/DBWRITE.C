/* Database write. */

extern char DbList[];
extern long DbKeyBuf;
extern int DbKeyLimit;
extern int DbKeyLen;
extern int DbError;
extern int far DbStore();
extern int far DbAddKeys();
extern int far DbPackKey();
extern int far IxLocate();
extern int far ChainFind();

int far DbWrite(long db, char far *record, long field)
{
    int result;
    long offset;

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        result = -1;
    } else {
        if ((result = DbStore(db, field, (char far *)&offset)) == 1) {
            if ((result = DbAddKeys(db, field, offset)) != 1) ;
        }
    }
    if (record && result == 1) {
        (*(int far *)(record + 24)) = 1;
        if (!(*(int far *)(record + 4))) {
            (*(long far *)(record + 26)) = offset;
        } else {
            if ((DbKeyLen = DbPackKey(record, field, DbKeyBuf, DbKeyLimit))
                == (-1) || (IxLocate((*(long far *)(record + 10)), DbKeyBuf,
                DbKeyLen, (char far *)&offset)) != 2) {
                result = -1;
            }
        }
    }
    return result;
}
