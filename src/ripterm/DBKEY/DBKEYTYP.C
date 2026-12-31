/* Database key type. */

extern int DbError;  /* Database error shared across routines */
extern int far IxReadKey();

/* Handle key type in the record database. Calls IxReadKey. */
int far DbKeyType(long db, int record)
{
    int temp;
    char temp2;

    if ((temp = IxReadKey(db, (char far *)&temp2, 1)) != 1) {
        if (temp == (-1)) {
            DbError = 9;
        } else {
            DbError = 4;
        }
        return -1;
    }
    if (temp2 == record) {
        return 1;
    }
    return 0;
}
