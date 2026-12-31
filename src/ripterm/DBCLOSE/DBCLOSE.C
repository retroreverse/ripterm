/* Database close. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbCloseKeys();
extern int far DbCloseFile();
extern int far DbFlush();
extern int far ChainFind();

/* Close database. Uses ChainFind and DbCloseFile. */
int far DbClose(long db)
{
    int result;  /* Value returned to the caller */

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return -1;
    }
    result = 1;
    if ((DbFlush(db)) == (-1)) {
        result = -1;
    }
    if ((DbCloseKeys(db)) == (-1)) {
        result = -1;
    }
    if ((DbCloseFile(db)) == (-1)) {
        result = -1;
    }
    return result;
}
