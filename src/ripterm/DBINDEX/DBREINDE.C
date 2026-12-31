/* Database reindex. */

extern char DbList[];  /* Database list shared across routines */
extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbKeySpec();
extern int far DbIndexRecords();
extern int far DbFieldList();
extern long far DbBuffer();
extern long far DbField();
extern long far DbOpenIndex();
extern int far DbCloseIndex();
extern int far DbFirst();
extern long far DbSchema();
extern int far IxAdd();
extern int far ChainAdd();
extern int far ChainFind();

/* Handle reindex in the record database. Uses ChainFind and DbFirst. */
int far DbReindex(char far *db, long record, char far *field)
{
    int i, pos;  /* Result from DbKeySpec */
    int temp;
    long offset;  /* Result from DbOpenIndex */
    long offset2;  /* Result from DbSchema */
    long offset3;  /* Result from DbField */
    int temp2;

    DbError = 0;
    if (!(ChainFind(DbList, db))) {
        DbError = 1;
        return -1;
    }
    if (DbField(record, DbBuffer(db))) {
        DbError = 17;
        return -1;
    }
    if (!(offset2 = DbSchema(db))) {
        return -1;
    }
    i = 0;
    while ((*(long far *)(field + (i << 2)))) {
        offset3 = DbField((*(long far *)(field + (i << 2))), offset2);
        if (!offset3) {
            DbError = 18;
            return -1;
        }
        i++;
    }
    pos = DbKeySpec(record, field, DbKeyBuf, DbKeyLimit);
    if (pos == (-1) || (temp = DbFieldList(db)) == (-1)) {
        return -1;
    }
    if ((i = IxAdd((*(long far *)(db + 28)), DbKeyBuf, pos, (long)temp, 0))
        != 1) {
        if (i == (-1)) {
            DbError = 9;
        }
        return i;
    } else {
        offset = DbOpenIndex(db, DbKeyBuf, pos, temp);
        if (!offset) {
            temp2 = DbError;
            DbCloseIndex(db, offset);
            DbError = temp2;
            return -1;
        }
        (*(int far *)(db + 36))++;
        ChainAdd(db + 38, offset);
        if ((i = DbIndexRecords(db, offset)) == 1 && (DbFirst(db, offset)) ==
            (-1)) {
            i = -1;
        }
    }
    return i;
}
