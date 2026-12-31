/* Database new index. */

extern int DbError;  /* Database error shared across routines */
extern long far malloc();

/* Handle new index in the record database. Calls malloc. */
long far DbNewIndex(void)
{
    char far *cursor;  /* Result from malloc */

    if (!(cursor = (char far *)malloc(30))) {
        DbError = 5;
        return 0L;
    }
    (*(long far *)cursor) = 0L;
    (*(int far *)(cursor + 4)) = 0;
    (*(long far *)(cursor + 6)) = 0L;
    (*(long far *)(cursor + 10)) = 0L;
    (*(long far *)(cursor + 14)) = 0L;
    (*(int far *)(cursor + 18)) = 0;
    (*(long far *)(cursor + 20)) = 0L;
    (*(int far *)(cursor + 24)) = -2;
    (*(long far *)(cursor + 26)) = 0L;
    return cursor;
}
