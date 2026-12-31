/* Find an open database. */

extern long DbList;
extern int DbError;
extern int far strcmp();
extern long far DbName();

long far DbLookup(long db)
{
    char far *cursor;
    char buf[80];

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
