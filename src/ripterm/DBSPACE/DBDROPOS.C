/* Database drop pos. */

extern int DbError;
extern int far DbPosKey();
extern int far IxDelete();

int far DbDropPos(long db, int record, long field)
{
    char buf[6];

    DbPosKey(field, buf);
    if ((IxDelete(db, buf, 5, (long)record)) == (-1)) {
        DbError = 9;
        return -1;
    }
    return 1;
}
