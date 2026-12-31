/* Database index records. */

extern long DbIndexRecordsBuf;  /* Working buffer used by DbIndexRecords */
extern long DbinitPhysicalIndexPtr;  /* Dbinit physical index pointer shared across routines */
extern int far DbNext();
extern int far DbFirst();
extern long far DbLoad();
extern int far DbFreeRecord();
extern long far DbSelect();
extern int far DbAddKey();

/* Handle index records in the record database. Uses DbSelect and DbFreeRecord. */
int far DbIndexRecords(char far *db, long record)
{
    int result, pos;  /* Value returned to the caller, Result from DbFirst */
    int temp;
    char far *cursor;  /* Result from DbLoad */
    char far *cursor2;  /* Result from DbSelect */
    long offset;  /* Displacement */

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
