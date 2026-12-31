/* Database create. */

extern int DbError;  /* Database error shared across routines */
extern int far unlink();
extern int far DbCreateIndex();
extern int far DbCreateFile();
extern int far DbOpen();
extern long far DbLookup();
extern long far DbName();
extern long far IndexName();
extern int far DbInit();
extern int far IxPageSize();

/* Create database. Uses IxPageSize and DbOpen. */
long far DbCreate(long db, int record, long field)
{
    char buf[80];  /* Passed to DbCreateFile */
    char buf2[80];  /* Passed to DbCreateIndex */

    DbError = 0;
    if (!(IxPageSize()) && (DbInit(5, 512)) != 1) {
        return 0L;
    }
    if (DbLookup(db)) {
        DbError = 3;
        return 0L;
    }
    if (!(DbName(db, buf, 78)) || !(IndexName(db, buf2, 78))) {
        DbError = 16;
        return 0L;
    }
    if ((DbCreateFile(buf, field)) == (-1)) {
        return 0L;
    }
    if ((DbCreateIndex(buf2, record)) == (-1)) {
        unlink(buf);
        return 0L;
    }
    DbOpen(db);
}
