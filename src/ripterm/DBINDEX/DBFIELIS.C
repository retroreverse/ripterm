/* Database field list. */

extern int DbError;  /* Database error shared across routines */

/* Handle field list in the record database. Called by DbReindex. */
int far DbFieldList(char far *db)
{
    int i, j;
    char far *cursor;  /* Current position */

    i = 0;
    do {
        j = 0;
        cursor = (*(char far * far *)(db + 38));
        while (cursor) {
            if ((*(int far *)(cursor + 4)) == i) {
                j = 1;
                break;
            }
            cursor = (*(char far * far *)cursor);
        }
        if (!j) {
            break;
        }
        i++;
    } while (i < 32767);
    if (i >= 32767) {
        DbError = 13;
        return -1;
    }
    return i;
}
