/* Select database index. */

extern char DbList[];
extern int DbError;
extern int far stricmp();
extern int far ChainFind();

long far DbSelect(char far *db, long name)
{
    char far *cursor;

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
