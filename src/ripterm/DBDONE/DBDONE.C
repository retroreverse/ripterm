/* Close the databases and release the key buffer. */

extern int IxCache, IxCacheSeg;  /* Used together in DbDone */
extern int DbList, DbDoneValue;  /* Used together in DbDone */
extern int DbKeyBuf, DbDoneValue2;  /* Used together in DbDone */
extern int DbError;  /* Database error shared across routines */
extern void far farfree();
extern void far DbBuffer();
extern int far DbClose();
extern void far DbScratch();
extern int far IxDone();

/* Close the databases and release the key buffer. Uses DbBuffer and IxDone. */
int far DbDone(void)
{
    int error;  /* Local copy of DbError */

    DbError = error = 0;
    DbBuffer(0L);
    DbScratch(0L, 0L);
    while (DbList | DbDoneValue) {
        if (DbClose(DbList, DbDoneValue) == -1 && !error)
            error = DbError;
    }
    if ((IxCache | IxCacheSeg) && IxDone() == -1)
        error = 9;
    if (DbKeyBuf | DbDoneValue2) {
        farfree(DbKeyBuf, DbDoneValue2);
        DbDoneValue2 = 0;
        DbKeyBuf = 0;
    }
    if (!(DbError = error))
        return 1;
    return -1;
}
