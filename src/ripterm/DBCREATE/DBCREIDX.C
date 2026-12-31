/* Database create index. */

extern int DbError;  /* Database error shared across routines */
extern int IxError;  /* Index error shared across routines */
extern int far unlink();
extern int far DbIndexHeader();
extern int far DbCompare();
extern long far IxCreate();
extern int far IxClose();

/* Create database index. Uses IxCreate and IxClose. */
int far DbCreateIndex(long db, int record)
{
    long offset;  /* Result from IxCreate */

    if (!(offset = IxCreate(db, DbCompare, record))) {
        if (IxError == 13) {
            DbError = 20;
        } else {
            DbError = 9;
        }
        return -1;
    }
    if ((DbIndexHeader(offset)) != 1) {
        IxClose(offset);
        unlink(db);
        return -1;
    }
    IxClose(offset);
    return 1;
}
