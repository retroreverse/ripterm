/* Database search key. */

extern int far strcpy();
extern int far strlen();

/* Search database key. Calls strlen and strcpy. */
int far DbSearchKey(char far *db, char far *record, char far *field, int
    length)
{
    int i, j;
    int length2;  /* Length 2 */

    i = 0;
    (*(char far *)field) = (*(char far *)(db + 4));
    (*(int *)(char *)&field)++;
    i++;
    j = 0;
    while ((*(int far *)(db + 18)) > j) {
        length2 = (strlen((*(long far *)(record + (j << 2))))) + 1;
        if ((i + length2) > length) {
            i = -1;
            break;
        }
        strcpy(field, (*(long far *)(record + (j << 2))));
        (*(int *)(char *)&field) += length2;
        i += length2;
        j++;
    }
    return i;
}
