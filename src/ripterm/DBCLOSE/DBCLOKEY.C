/* Database close keys. */

extern int DbError;  /* Database error shared across routines */
extern int far farfree();
extern int far DbCloseIndex();
extern int far IxClose();

/* Close database keys. Calls IxClose and DbCloseIndex. */
int far DbCloseKeys(char far *db)
{
    int result;  /* Value returned to the caller */
    long offset;  /* Displacement */

    result = 1;
    if ((*(long far *)(db + 24))) {
        farfree((*(long far *)(db + 24)));
        (*(long far *)(db + 24)) = 0L;
    }
    if ((*(long far *)(db + 28))) {
        if ((IxClose((*(long far *)(db + 28)))) != 1) {
            DbError = 9;
            result = -1;
        }
        (*(long far *)(db + 28)) = 0L;
    }
    if ((*(long far *)(db + 32))) {
        if ((IxClose((*(long far *)(db + 32)))) != 1) {
            DbError = 9;
            result = -1;
        }
        (*(long far *)(db + 32)) = 0L;
    }
    while ((offset = (*(long far *)(db + 38)))) {
        if ((DbCloseIndex(db, offset)) != 1) {
            result = -1;
        }
        (*(int far *)(db + 36))--;
    }
    (*(long far *)(db + 38)) = 0L;
    return result;
}
