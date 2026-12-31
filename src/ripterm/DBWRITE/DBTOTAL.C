/* Database total. */

/* Handle total in the record database. Called by DbResize and DbStore. */
int far DbTotal(char far *lengths, int count)
{
    int i, j;

    i = 0;
    j = 0;
    while (j < count) {
        i += (*(int far *)(lengths + (j << 1)));
        j++;
    }
    return i;
}
