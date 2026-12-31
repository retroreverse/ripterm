/* Database startup. */

extern int DbError;
extern int far atexit();
extern int far DbDone();
extern int far IxInit();
extern int far IxPageSize();

int far DbInit(long db)
{
    if (IxPageSize()) {
        DbError = 22;
        return -1;
    }
    atexit(DbDone);
    if ((IxInit(db)) == (-1)) {
        DbError = 9;
        return -1;
    }
    DbError = 0;
    return 1;
}
