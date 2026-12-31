/* Build a composite key. */

extern int DbError;  /* Database error shared across routines */
extern int far strcpy();
extern int far strlen();

/* Pack database key. Calls strlen and strcpy. */
int far DbPackKey(char far *db, char far *record, char far *field, int length)
{
    int i, j;
    int length2;  /* Length 2 */
    long offset;  /* Passed to strlen */
    char far *cursor;  /* Current position */

    i = 0;
    (*(char far *)field) = (*(char far *)(db + 4));
    (*(int *)(char *)&field)++;
    i++;
    cursor = (*(char far * far *)(db + 20));
    j = 0;
    while ((*(int far *)(db + 18)) > j) {
        offset = (*(long far *)(record + ((*(int far *)cursor) << 2)));
        (*(int *)(char *)&cursor) += 2;
        if (!offset) {
            break;
        }
        length2 = (strlen(offset)) + 1;
        if ((i + length2) > length) {
            i = -1;
            DbError = 11;
            break;
        }
        strcpy(field, offset);
        (*(int *)(char *)&field) += length2;
        i += length2;
        j++;
    }
    return i;
}
