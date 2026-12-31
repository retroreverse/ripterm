/* Fetch the selected record and split its fields. */

extern char DbList[];  /* Database list shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbReadData();
extern int far DbUnpack();
extern int far DbReadSize();
extern int far IxCurrent();
extern int far ChainFind();

/* Handle read in the record database. Uses ChainFind and DbUnpack. */
int far DbRead(char far *db, char far *index, long fields, char far *buffer,
    int capacity)
{
    int status;  /* Result from IxCurrent */
    long position;  /* Position */
    int length;  /* Data length */

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return -1;
    }
    if (!(ChainFind(db + 38, index))) {
        DbError = 2;
        return -1;
    }
    if ((*(int far *)(index + 24)) != 1) {
        return (*(int far *)(index + 24));
    }
    if (!(*(int far *)(index + 4))) {
        position = (*(long far *)(index + 26));
        if (position) {
            goto resume;
        }
        DbError = 4;
        return -1;
    }
    if ((status = IxCurrent((*(long far *)(index + 10)), (char far
        *)&position)) != 1) {
        if (status == (-2) || status == (-3)) {
            (*(int far *)(index + 24)) = status;
        } else {
            if (status == (-1)) {
                DbError = 9;
            }
        }
        return status;
    }
resume:;
    (*(int far *)(index + 24)) = 1;
    if ((DbReadSize((*(int far *)(db + 8)), position, (char far *)&length))
        == (-1)) {
        return -1;
    }
    if (length >= capacity) {
        length = capacity - 1;  /* leave room for the terminator */
        if ((status = DbReadData((*(int far *)(db + 8)), position, length,
            buffer)) == (-1)) {
            return -1;
        }
        (*(char far *)(buffer + status)) = 0;
        status++;
    } else {
        if ((status = DbReadData((*(int far *)(db + 8)), position, length,
            buffer)) == (-1)) {
            return -1;
        }
    }
    DbUnpack(buffer, status, fields, (*(int far *)(db + 10)));
    return 1;
}
