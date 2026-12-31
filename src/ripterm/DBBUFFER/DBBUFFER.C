/* Database buffer allocation. */

extern int DbBufferValue;  /* Referenced by DbBuffer */
extern char far *DbBufferBuf;  /* Working buffer used by DbBuffer */
extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far farfree();
extern long far malloc();
extern int far ChainFind();

/* Database operation for buffer. Return DbBufferBuf. */
long far DbBuffer(char far *db)
{
    int i;
    char far *cursor;  /* Current position */

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        if (db) {
            DbError = 1;
        } else {
            if (DbBufferBuf) {
                farfree(DbBufferBuf);
                DbBufferBuf = (char far *)0L;
                DbBufferValue = 0;
            }
        }
        return 0L;
    }
    if (((*(int far *)(db + 36)) + 1) > DbBufferValue) {
        if (DbBufferBuf) {
            farfree(DbBufferBuf);
            DbBufferBuf = (char far *)0L;
            DbBufferValue = 0;
        }
        DbBufferBuf = (char far *)malloc(((*(int far *)(db + 36)) + 1) << 2);
        if (!DbBufferBuf) {
            DbError = 5;
            return 0L;
        }
        DbBufferValue = (*(int far *)(db + 36)) + 1;
    }
    cursor = (*(char far * far *)(db + 38));
    i = 0;
    while (cursor && (*(int far *)(db + 36)) > i) {
        (*(long far *)(DbBufferBuf + (i << 2))) = (*(long far *)(cursor + 6));
        cursor = (*(char far * far *)cursor);
        i++;
    }
    (*(long far *)(DbBufferBuf + (i << 2))) = 0L;
    return DbBufferBuf;
}
