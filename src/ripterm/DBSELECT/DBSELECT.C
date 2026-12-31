/* Select database index. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far stricmp();
extern int far ChainFind();

/* Select database. Calls ChainFind. */
long far DbSelect(char far *db, long name)
{
    char far *cursor;  /* Value returned to the caller */

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
    } else {
        cursor = (*(char far * far *)(db + 38));
        while (cursor) {
            if (!(stricmp((*(long far *)(cursor + 6)), name))) {
                return cursor;
            }
            cursor = (*(char far * far *)cursor);
        }
        if (!(*(long far *)(db + 24))) {
            DbError = 12;
        } else {
            DbError = 8;
        }
    }
    return 0L;
}
