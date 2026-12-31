/* Database write. */

extern char DbList[];  /* Database list shared across routines */
extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbKeyLen;  /* Database key length shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbStore();
extern int far DbAddKeys();
extern int far DbPackKey();
extern int far IxLocate();
extern int far ChainFind();

/* Write database. Uses ChainFind and IxLocate. */
int far DbWrite(long db, char far *record, long field)
{
    int result;  /* Result from DbStore */
    long offset;  /* Displacement */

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
