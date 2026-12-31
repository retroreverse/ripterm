/* Database new. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern long far malloc();
extern int far ChainAdd();

/* Handle new in the record database. Calls ChainAdd. */
long far DbNew(void)
{
    char far *cursor;  /* Result from malloc */

    if (!(cursor = (char far *)malloc(42))) {
        DbError = 5;
        return 0L;
    }
    (*(long far *)(cursor + 4)) = 0L;
    (*(int far *)(cursor + 8)) = -1;
    (*(int far *)(cursor + 10)) = 0;
    (*(long far *)(cursor + 12)) = 0L;
    (*(long far *)(cursor + 16)) = 0L;
    (*(long far *)(cursor + 20)) = 0L;
    (*(long far *)(cursor + 24)) = 0L;
    (*(long far *)(cursor + 28)) = 0L;
    (*(long far *)(cursor + 32)) = 0L;
    (*(int far *)(cursor + 36)) = 0;
    (*(long far *)(cursor + 38)) = 0L;
    ChainAdd(DbList, cursor);
    return cursor;
}
