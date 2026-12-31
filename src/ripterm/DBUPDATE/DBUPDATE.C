/* Database update. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbResize();
extern int far DbChangeKeys();
extern long far DbLoad();
extern int far DbFreeRecord();
extern int far IxCurrent();
extern int far ChainFind();

/* Update database. Uses ChainFind and DbFreeRecord. */
int far DbUpdate(char far *db, char far *record, long field)
{
    int result;  /* Result from IxCurrent */
    char far *cursor;  /* Result from DbLoad */
    long offset;  /* Displacement */
    long offset2;  /* Offset 2 */

    DbError = 0;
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
                return result;
            }
            if (result == (-1)) {
                DbError = 9;
            }
            return result;
        }
    }
    if (!(cursor = (char far *)DbLoad((*(int far *)(db + 8)), offset, (*(int
        far *)(db + 10))))) {
        return -1;
    }
    result = DbResize(db, cursor, offset, field, (char far *)&offset2);
    if (result == 1) {
        result = DbChangeKeys(db, (*(long far *)(cursor + 6)), offset, field,
            offset2);
    }
    DbFreeRecord(cursor);
    return result;
}
