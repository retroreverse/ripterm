/* Database find. */

extern char DbList[];  /* Database list shared across routines */
extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbKeyLen;  /* Database key length shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbKeyType();
extern int far IxFind();
extern int far ChainFind();
extern int far DbSearchKey();

/* Find database. Uses ChainFind and DbKeyType. */
int far DbFind(char far *db, char far *record, long field)
{
    int result;  /* Result from IxFind */
    char buf[4];  /* Working buffer */

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return -1;
    }
    if (!(ChainFind(db + 38, record))) {
        DbError = 2;
        return -1;
    }
    if (!(*(int far *)(record + 4))) {
        DbError = 6;
        return -1;
    }
    DbKeyLen = DbSearchKey(record, field, DbKeyBuf, DbKeyLimit);
    if (DbKeyLen == (-1)) {
        DbError = 11;
        return -1;
    }
    result = IxFind((*(long far *)(record + 10)), DbKeyBuf, DbKeyLen, buf);
    if (result == (-2) || result == (-3)) {
        (*(int far *)(record + 24)) = result;
        result = 3;
    } else {
        if (result == 2) {
            (*(int far *)(record + 24)) = 1;
        } else {
            if (result == 3) {
                (*(int far *)(record + 24)) = ((DbKeyType((*(long far
                    *)(record + 10)), (*(int far *)(record + 4)))) == 1 ? 1 :
                    -3);
            } else {
                result = -1;
                DbError = 9;
            }
        }
    }
    return result;
}
