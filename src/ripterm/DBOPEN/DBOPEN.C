/* Database open. */

extern long DbKeyBuf;
extern int DbKeyLimit;
extern int DbKeyLen;
extern int DbError;
extern long far malloc();
extern long far DbNew();
extern int far DbOpenFile();
extern int far DbOpenKeys();
extern int far DbNewKey();
extern int far DbCloseKeys();
extern int far DbCloseFile();
extern long far DbLookup();
extern long far DbName();
extern long far IndexName();
extern int far DbInit();
extern int far IxPageSize();

long far DbOpen(long db)
{
    long result;
    char buf[80];
    char buf2[80];

    DbError = 0;
    if (!(IxPageSize()) && (DbInit(5, 512)) != 1) {
        return 0L;
    }
    if (DbLookup(db)) {
        DbError = 3;
        return 0L;
    }
    if (!DbKeyBuf) {
        DbKeyLimit = IxPageSize();
        if (!(DbKeyBuf = malloc(DbKeyLimit))) {
            DbError = 5;
            return 0L;
        }
        DbKeyLen = 0;
    }
    if (!(DbName(db, buf, 78)) || !(IndexName(db, buf2, 78))) {
        DbError = 16;
        return 0L;
    }
    if (!(result = DbNew())) {
        return 0L;
    }
    if ((DbOpenFile(result, buf)) == (-1)) {
        DbCloseFile(result);
        return 0L;
    }
    if ((DbOpenKeys(result, buf2)) == (-1)) {
        DbCloseKeys(result);
        if ((DbNewKey(result)) == (-1)) {
            return 0L;
        }
    }
    return result;
}
