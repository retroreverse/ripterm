/* Database first used. */

int cdecl __abs__(int);
extern int far DbReadSize();

/* Handle first used in the record database. Calls DbReadSize. */
int far DbFirstUsed(char far *db, char far *record)
{
    int temp;

    (*(long far *)(record + 26)) = (*(long far *)(db + 20));
    while ((DbReadSize((*(int far *)(db + 8)), (*(long far *)(record + 26)),
        (char far *)&temp)) == 1) {
        if (temp > 0) {
            (*(int far *)(record + 24)) = 1;
            return 1;
        }
        if (!temp) {
            break;
        }
        (*(long far *)(record + 26)) += (long)(unsigned)((__abs__(temp)) + 2);
    }
    (*(int far *)(record + 24)) = -3;
    (*(long far *)(record + 26)) = 0L;
    return -3;
}
