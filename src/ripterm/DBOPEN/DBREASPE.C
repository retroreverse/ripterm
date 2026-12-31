/* Database read spec. */

extern char DbspaceFlag;  /* Shared by DbKeySpec and DbReadSpec */
extern int DbError;  /* Database error shared across routines */
extern int far IxReadKey();
extern int far IxKeyLength();
extern int far IxNext();

/* Read database spec. Uses IxNext and IxReadKey. */
int far DbReadSpec(long db, char far *record, int field, long length, char
    far *pos)
{
    int value;  /* Result from IxNext */
    char buf[4];  /* Working buffer */

    if ((value = IxNext(db, buf)) == 1) {
        (*(int far *)pos) = (*(int *)buf);
        if ((IxKeyLength(db, length)) == (-1) || (IxReadKey(db, record,
            field)) == (-1)) {
            goto resume;
        }
        if ((*(char far *)record) != DbspaceFlag) {
            return -3;
        }
        return 1;
    }
    if (value == (-3)) {
        return -3;
    }
    if (value == (-1)) {
    resume:;
        DbError = 9;
    }
    return -1;
}
