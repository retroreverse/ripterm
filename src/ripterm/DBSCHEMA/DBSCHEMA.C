/* Database field definitions. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far ChainFind();

/* Handle schema in the record database. Calls ChainFind. */
long far DbSchema(char far *db)
{
    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return 0L;
    }
    return (*(long far *)(db + 12));
}
