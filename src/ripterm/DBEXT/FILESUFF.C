/* File type suffix. */

extern int far strcpy();
extern int far strlen();

/* Determine the file suffix. Calls strlen and strcpy. */
long far FileSuffix(char far *db, char far *record)
{
    char far *cursor;  /* Passed to strcpy */

    cursor = db + (strlen(db)) - 1;
    while ((*(unsigned int *)(char *)&cursor) > (*(unsigned int *)(char
        *)&db)) {
        if ((*(char far *)cursor) == 47 || (*(char far *)cursor) == 92) {
            break;
        }
        if ((*(char far *)cursor) == (*(char far *)record)) {
            strcpy(cursor, record);
            return db;
        }
        (*(int *)(char *)&cursor)--;
    }
    strcpy(db + (strlen(db)), record);
    return db;
}
