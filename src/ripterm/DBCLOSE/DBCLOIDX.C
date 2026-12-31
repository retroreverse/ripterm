/* Database close index. */

extern int DbError;  /* Database error shared across routines */
extern int far farfree();
extern int far IxClose();
extern int far ChainRemove();

/* Close database index. Calls IxClose and ChainRemove. */
int far DbCloseIndex(char far *db, char far *record)
{
    int result;  /* Value returned to the caller */

    result = 1;
    if ((*(long far *)(record + 6))) {
        farfree((*(long far *)(record + 6)));
        (*(long far *)(record + 6)) = 0L;
    }
    if ((*(long far *)(record + 10))) {
        if ((IxClose((*(long far *)(record + 10)))) != 1) {
            DbError = 9;
            result = -1;
        }
        (*(long far *)(record + 10)) = 0L;
    }
    if ((*(long far *)(record + 20))) {
        farfree((*(long far *)(record + 20)));
        (*(long far *)(record + 20)) = 0L;
    }
    ChainRemove(db + 38, record);
    farfree(record);
    return result;
}
