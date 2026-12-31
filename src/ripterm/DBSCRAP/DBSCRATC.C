/* Database scratch area. */

extern int DbScratchValue;  /* Referenced by DbScratch */
extern char far *DbScratchBuf;  /* Working buffer used by DbScratch */
extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far farfree();
extern long far malloc();
extern int far ChainFind();

/* Database operation for scratch. Return DbScratchBuf. */
long far DbScratch(char far *db, char far *record)
{
    int i;

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        if (db) {
            DbError = 1;
        } else {
            if (DbScratchBuf) {
                farfree(DbScratchBuf);
                DbScratchBuf = (char far *)0L;
                DbScratchValue = 0;
            }
        }
        return 0L;
    }
    if (!(ChainFind(db + 38, record))) {
        DbError = 2;
        return 0L;
    }
    if (((*(int far *)(record + 18)) + 1) > DbScratchValue) {
        if (DbScratchBuf) {
            farfree(DbScratchBuf);
            DbScratchBuf = (char far *)0L;
            DbScratchValue = 0;
        }
        DbScratchBuf = (char far *)malloc(((*(int far *)(record + 18)) + 1)
            << 2);
        if (!DbScratchBuf) {
            DbError = 5;
            return 0L;
        }
        DbScratchValue = (*(int far *)(record + 18)) + 1;
    }
    i = 0;
    while ((*(int far *)(record + 18)) > i) {
        (*(long far *)(DbScratchBuf + (i << 2))) = (*(long far *)((*(char far
            * far *)(db + 12)) + ((*(int far *)((*(char far * far *)(record +
            20)) + (i << 1))) << 2)));
        i++;
    }
    (*(long far *)(DbScratchBuf + (i << 2))) = 0L;
    return DbScratchBuf;
}
