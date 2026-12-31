/* Database size. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbReadSize();
extern int far IxCurrent();
extern int far ChainFind();

/* Handle size in the record database. Uses ChainFind and DbReadSize. */
int far DbSize(char far *db, char far *record, char far *field)
{
    int result;  /* Result from IxCurrent */
    long offset;  /* Displacement */

    DbError = 0;
    (*(int far *)field) = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return -1;
    }
    if (!(ChainFind(db + 38, record))) {
        DbError = 2;
        return -1;
    }
    if ((*(int far *)(record + 24)) != 1) {
        return (*(int far *)(record + 24));
    }
    if (!(*(int far *)(record + 4))) {
        offset = (*(long far *)(record + 26));
    } else {
        if ((result = IxCurrent((*(long far *)(record + 10)), (char far
            *)&offset)) != 1) {
            if (result == (-2) || result == (-3)) {
                (*(int far *)(record + 24)) = result;
            } else {
                if (result == (-1)) {
                    DbError = 9;
                }
            }
            return result;
        }
    }
    (*(int far *)(record + 24)) = 1;
    return DbReadSize((*(int far *)(db + 8)), offset, field);
}
