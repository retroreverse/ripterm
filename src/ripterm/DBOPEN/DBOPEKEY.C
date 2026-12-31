/* Database open keys. */

extern long DbKeyBuf;  /* Working buffer used by DbAddKey */
extern int DbKeyLimit;  /* Database key limit shared across routines */
extern int DbError;  /* Database error shared across routines */
extern long far malloc();
extern int far strcpy();
extern int far strlen();
extern int far DbReadSpec();
extern int far DbCompare();
extern long far IxOpen();
extern int far ChainAdd();

/* Local call target for BCC. The object joiner resolves DbOpenIndex in its own module. */
long far DbOpenIndex() { }

/* Open database keys. Uses IxOpen and ChainAdd. */
int far DbOpenKeys(char far *db, long record)
{
    int value;  /* Result from DbReadSpec */
    long offset;  /* Result from DbOpenIndex */
    long offset2;  /* Offset 2 */

    if (!((*(long far *)(db + 24)) = malloc((strlen(record)) + 1))) {
        DbError = 5;
        return -1;
    }
    strcpy((*(long far *)(db + 24)), record);
    if (!((*(long far *)(db + 28)) = IxOpen(record, DbCompare)) || !((*(long
        far *)(db + 32)) = IxOpen(record, DbCompare))) {
        DbError = 12;
        return -1;
    }
    (*(long far *)(db + 38)) = 0L;
    while ((value = DbReadSpec((*(long far *)(db + 28)), DbKeyBuf, DbKeyLimit,
        (char far *)&offset2, ((char far *)&offset2 + 2))) == 1) {
        if (!(offset = DbOpenIndex(db, DbKeyBuf, offset2))) {
            value = -1;
            break;
        }
        (*(int far *)(db + 36))++;
        ChainAdd(db + 38, offset);
    }
    if (value == (-1)) {
        return -1;
    }
    return 1;
}
