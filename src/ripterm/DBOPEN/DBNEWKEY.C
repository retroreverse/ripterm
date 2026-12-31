/* Database new key. */

extern long DbinitPhysicalIndexPtr;  /* Dbinit physical index pointer shared across routines */
extern int DbError;  /* Database error shared across routines */
extern long far malloc();
extern int far strcpy();
extern int far strlen();
extern long far DbNewIndex();
extern int far ChainAdd();

/* Handle new key in the record database. Calls DbNewIndex and ChainAdd. */
int far DbNewKey(char far *db)
{
    int i;
    char far *cursor;  /* Result from DbNewIndex */

    if (!(cursor = (char far *)DbNewIndex())) {
        return -1;
    }
    (*(int far *)(cursor + 4)) = 0;
    if (!((*(long far *)(cursor + 6)) =
        malloc((strlen(DbinitPhysicalIndexPtr)) + 1))) {
    resume:;
        DbError = 5;
        return -1;
    }
    strcpy((*(long far *)(cursor + 6)), DbinitPhysicalIndexPtr);
    (*(long far *)(cursor + 14)) = (*(long *)&db);
    (*(long far *)(cursor + 26)) = 0L;
    (*(int far *)(cursor + 18)) = (*(int far *)(db + 10));
    if (!((*(long far *)(cursor + 20)) = malloc((*(int far *)(cursor + 18))
        << 1))) {
        goto resume;
    }
    i = 0;
    while ((*(int far *)(cursor + 18)) > i) {
        (*(int far *)((*(char far * far *)(cursor + 20)) + (i << 1))) = i;
        i++;
    }
    (*(int far *)(db + 36)) = 1;
    ChainAdd(db + 38, cursor);
    return 1;
}
