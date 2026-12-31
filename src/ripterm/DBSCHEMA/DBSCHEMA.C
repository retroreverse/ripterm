/* Database field definitions. */

extern char DbList[];
extern int DbError;
extern int far ChainFind();

long far DbSchema(char far *db)
{
    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return 0L;
    }
    return (*(long far *)(db + 12));
}
