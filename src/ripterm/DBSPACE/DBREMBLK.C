/* Database remove block. */

extern int far DbDropSize();
extern int far DbDropPos();

/* Remove database block. Calls DbDropSize and DbDropPos. */
long far DbRemoveBlock(long db, int record, long field)
{
    if ((DbDropSize(db, record, field)) == (-1) || (DbDropPos(db, record,
        field)) == (-1)) {
        return 0L;
    }
    return field;
}
