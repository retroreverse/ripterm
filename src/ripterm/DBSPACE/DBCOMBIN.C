/* Database combine. */

extern int far DbAdjacent();
extern long far DbRemoveBlock();
extern long far DbSplitBlock();

/* Handle combine in the record database. Uses DbAdjacent and DbRemoveBlock. */
int far DbCombine(char far *db, long record, int field, long length, int pos,
    long size, int option)
{
    if ((DbAdjacent(record, field, length)) == 1 && (DbAdjacent(length, pos,
        size)) == 1 && (((((long)field) + ((long)pos)) + ((long)option)) +
        4L) <= 32767L) {
        if (!(DbSplitBlock(db, field, record, ((field + pos) + option) + 4,
            record))) {
            return -1;
        }
        if (!(DbRemoveBlock((*(long far *)(db + 32)), option, size))) {
            return -1;
        }
        return 1;
    }
    if ((DbAdjacent(record, field, length)) == 1 && ((((long)field) +
        ((long)pos)) + 2L) <= 32767L) {
        if (!(DbSplitBlock(db, field, record, (field + pos) + 2, record))) {
            return -1;
        }
        return 1;
    }
    if ((DbAdjacent(length, pos, size)) == 1 && ((((long)pos) +
        ((long)option)) + 2L) <= 32767L) {
        if (!(DbSplitBlock(db, option, size, (pos + option) + 2, length))) {
            return -1;
        }
        return 1;
    }
    return 0;
}
