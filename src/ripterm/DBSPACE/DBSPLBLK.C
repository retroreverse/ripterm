/* Database split block. */

extern int far DbWriteSize();
extern int far DbChangeSize();
extern int far DbChangePos();

/* Split database block. Uses DbWriteSize and DbChangePos. */
long far DbSplitBlock(char far *db, int record, long field, int length, long
    pos)
{
    if ((DbWriteSize((*(int far *)(db + 8)), pos, -length)) == (-1)) {
        return -1L;
    }
    if ((DbChangeSize((*(long far *)(db + 32)), record, field, length, pos))
        == (-1) || (DbChangePos((*(long far *)(db + 32)), record, field,
        length, pos)) == (-1)) {
        return 0L;
    }
    return pos;
}
