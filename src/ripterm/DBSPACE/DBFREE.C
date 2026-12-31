/* Combine adjacent holes before updating both indexes. */

extern int DbError;  /* Database error shared across routines */
extern int far DbWriteSize();
extern int far DbGetBlock();
extern int far DbCombine();
extern int far DbAddSize();
extern int far DbAddPos();
extern int far DbPosKey();
extern int far IxFind();
extern int far IxPrev();

/* Handle free in the record database. Uses DbPosKey and DbAddPos. */
int far DbFree(char far *db, long record, int field)
{
    char buf[6];  /* Working buffer */
    long offset;  /* Displacement */
    int temp;
    long offset2;  /* Offset 2 */
    int temp2;
    char buf2[4];  /* Buffer 2 */
    long offset3;  /* Passed to IxFind */
    int temp3;

    offset3 = (*(long far *)(db + 32));
    DbPosKey(record, buf);
    if ((IxFind(offset3, buf, 5, buf2)) == (-1)) {
    resume:;
        DbError = 9;
        return -1;
    }
    DbGetBlock(offset3, (char far *)&offset, (char far *)&temp);
    if ((IxPrev(offset3, buf2)) == (-1)) {
        goto resume;
    }
    DbGetBlock(offset3, (char far *)&offset2, (char far *)&temp2);
    if ((temp3 = DbCombine(db, offset2, temp2, record, field, offset, temp))
        == (-1) || (temp3 != 1 && ((DbWriteSize((*(int far *)(db + 8)),
        record, -field)) == (-1) || (DbAddSize(offset3, field, record)) ==
        (-1) || (DbAddPos(offset3, field, record)) == (-1)))) {
        return -1;
    }
    return 1;
}
