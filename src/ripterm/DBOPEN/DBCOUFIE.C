/* Database count fields. */

/* Process field events for the database count dialog. Called by DbParseSpec. */
int far DbCountFields(char far *db, int record)
{
    int i;

    i = 0;
    while ((record--) > 0) {
        if ((*(char far *)(db++)) == 0) {
            i++;
        }
    }
    return i;
}
