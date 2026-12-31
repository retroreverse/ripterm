/* Database key type. */

extern int DbError;
extern int far IxReadKey();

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
