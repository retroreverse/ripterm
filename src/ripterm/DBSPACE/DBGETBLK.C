/* Database get block. */

extern char PositionTag;  /* Position tag shared across routines */
extern int DbError;  /* Database error shared across routines */
extern int far DbUnpackPos();
extern int far IxCurrent();
extern int far IxReadKey();

/* Get database block. Uses IxReadKey and DbUnpackPos. */
int far DbGetBlock(long db, char far *record, char far *field)
{
    int value;  /* Result from IxReadKey */
    char buf[6];  /* Passed to DbUnpackPos */
    char buf2[4];  /* Buffer 2 */

    (*(long far *)record) = 0L;
    (*(int far *)field) = 0;
    value = IxReadKey(db, buf, 5);
    if (value != (-3) && value != (-2)) {
        if (value == (-1) || (IxCurrent(db, buf2)) == (-1)) {
            DbError = 9;
            return -1;
        }
        if ((*(char *)buf) == PositionTag) {
            DbUnpackPos(buf, record);
            (*(int far *)field) = (*(int *)buf2);
        }
    }
    return 1;
}
