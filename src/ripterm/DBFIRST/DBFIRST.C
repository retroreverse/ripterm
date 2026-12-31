/* Database first. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbFirstUsed();
extern int far DbKeyType();
extern int far IxFind();
extern int far ChainFind();

/* Handle first in the record database. Uses ChainFind and DbKeyType. */
int far DbFirst(char far *db, char far *record)
{
    int result;  /* Result from IxFind */
    char buf[4];  /* Working buffer */
    char temp;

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
        return DbFirstUsed(db, record);
    }
    temp = (*(char far *)(record + 4));
    if ((result = IxFind((*(long far *)(record + 10)), (char far *)&temp, 1,
        buf)) != 2 && result != 3) {
        if (result == (-3)) {
            (*(int far *)(record + 24)) = result;
        } else {
            DbError = 9;
        }
    } else {
        if ((result = DbKeyType((*(long far *)(record + 10)), (*(int far
            *)(record + 4)))) == 1) {
            (*(int far *)(record + 24)) = 1;
            return 1;
        }
        if (!result) {
            (*(int far *)(record + 24)) = -3;
            return -3;
        }
    }
    return result;
}
