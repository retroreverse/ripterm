/* Database close file. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far close();
extern int far farfree();
extern int far ChainRemove();

/* Close database file. Calls ChainRemove. */
int far DbCloseFile(char far *db)
{
    int result;  /* Value returned to the caller */

    result = 1;
    if (db) {
        if ((*(long far *)(db + 4))) {
            farfree((*(long far *)(db + 4)));
            (*(long far *)(db + 4)) = 0L;
        }
        if ((*(int far *)(db + 8)) != (-1)) {
            if ((close((*(int far *)(db + 8)))) == (-1)) {
                DbError = 7;
                result = -1;
            }
            (*(int far *)(db + 8)) = -1;
        }
        if ((*(long far *)(db + 12))) {
            farfree((*(long far *)(db + 12)));
            (*(long far *)(db + 12)) = 0L;
        }
        if ((*(long far *)(db + 16))) {
            farfree((*(long far *)(db + 16)));
            (*(long far *)(db + 16)) = 0L;
        }
    }
    ChainRemove(DbList, db);
    farfree(db);
    return result;
}
