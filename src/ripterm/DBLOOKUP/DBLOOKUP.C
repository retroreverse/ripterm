/* Find an open database. */

extern long DbList;  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far strcmp();
extern long far DbName();

/* Handle lookup in the record database. Calls DbName. */
long far DbLookup(long db)
{
    char far *cursor;  /* Value returned to the caller */
    char buf[80];  /* Working buffer */

    if (!(DbName(db, buf, 78))) {
        DbError = 16;
    } else {
        cursor = (*(char far * *)&DbList);
        while (cursor) {
            if (!(strcmp((*(long far *)(cursor + 4)), buf))) {
                return cursor;
            }
            cursor = (*(char far * far *)cursor);
        }
    }
    return 0L;
}
