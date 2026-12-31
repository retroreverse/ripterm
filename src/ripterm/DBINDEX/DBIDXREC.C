/* Database index records. */

extern long DbIndexRecordsBuf;
extern long DbinitPhysicalIndexPtr;
extern int far DbNext();
extern int far DbFirst();
extern long far DbLoad();
extern int far DbFreeRecord();
extern long far DbSelect();
extern int far DbAddKey();

int far DbIndexRecords(char far *db, long record)
{
    int result, pos;
    int temp;
    char far *cursor;
    char far *cursor2;
    long offset;

    result = 1;
    if (!(cursor2 = (char far *)DbSelect(db, DbinitPhysicalIndexPtr))) {
        return -1;
    }
    temp = (*(int far *)(db + 10));
    pos = DbFirst(db, cursor2);
    offset = 1L;
    for (; pos == 1; pos = DbNext(db, cursor2), offset += 1L) {
        if (!(cursor = (char far *)DbLoad((*(int far *)(db + 8)), (*(long far
            *)(cursor2 + 26)), temp)) || (DbAddKey(record, (*(long far
            *)(cursor + 6)), (*(long far *)(cursor2 + 26)))) == (-1)) {
            result = -1;
        }
        DbFreeRecord(cursor);
        if (DbIndexRecordsBuf) {
            ((int (far *)())DbIndexRecordsBuf)(offset);
        }
    }
    if (pos == (-1)) {
        return -1;
    }
    return result;
}
