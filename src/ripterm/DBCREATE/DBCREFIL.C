/* Database create file. */

extern int DbError;  /* Database error shared across routines */
extern int far close();
extern int far creat();
extern int far open();
extern int far unlink();
extern int far DbWriteHeader();

/* Create database file. Calls DbWriteHeader. */
int far DbCreateFile(long db, long record)
{
    int value;  /* Result from creat */

    if ((value = creat(db, 438)) == (-1)) {
    resume:;
        DbError = 7;
        return -1;
    }
    close(value);
    if ((value = open(db, -32764)) == (-1)) {
        goto resume;
    }
    if ((DbWriteHeader(value, record)) == (-1)) {
        close(value);
        unlink(db);
        return -1;
    }
    close(value);
    return 1;
}
