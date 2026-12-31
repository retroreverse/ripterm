/* Database add pos. */

extern int DbError;
extern int far DbPosKey();
extern int far IxAdd();

int far DbAddPos(long db, int record, long field)
{
    char buf[6];

    DbPosKey(field, buf);
    if ((IxAdd(db, buf, 5, (long)record, 0)) != 1) {
        DbError = 9;
        return -1;
    }
    return 1;
}
