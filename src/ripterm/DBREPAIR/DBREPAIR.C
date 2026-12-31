/* Missing index recovery. */

extern int DbError;  /* Database error shared across routines */
extern int far access();
extern int far DbCreateIndex();
extern int far DbOpenKeys();
extern int far DbCloseKeys();
extern long far IndexName();

/* Handle repair in the record database. Uses IndexName and DbOpenKeys. */
int far DbRepair(char far *db, int record, int field)
{
    char buf[80];  /* Passed to access */

    DbError = 0;
    if (!(IndexName((*(long far *)(db + 4)), buf, 78))) {
        DbError = 16;
        return -1;
    }
    if ((DbCloseKeys(db)) == (-1)) {
        return -1;
    }
    if (!(access(buf, 0)) && field != 1) {
        DbError = 21;
        return -1;
    }
    if ((DbCreateIndex(buf, record)) == (-1) || (DbOpenKeys(db, buf)) ==
        (-1)) {
        return -1;
    }
    return 1;
}
