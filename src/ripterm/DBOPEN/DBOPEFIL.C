/* Database open file. */

extern int DbError;  /* Database error shared across routines */
extern long far malloc();
extern int far open();
extern int far strcpy();
extern int far strlen();
extern int far DbReadHeader();

/* Open database file. Calls DbReadHeader. */
int far DbOpenFile(char far *db, long record)
{
    if (!((*(long far *)(db + 4)) = malloc((strlen(record)) + 1))) {
        DbError = 5;
        return -1;
    }
    strcpy((*(long far *)(db + 4)), record);
    if (((*(int far *)(db + 8)) = open(record, -32764)) == (-1)) {
        DbError = 10;
        return -1;
    }
    if ((DbReadHeader(db)) == (-1)) {
        return -1;
    }
    return 1;
}
