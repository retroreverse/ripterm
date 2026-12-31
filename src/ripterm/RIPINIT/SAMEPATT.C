/* Compare the sixteen pattern cells. */

/* Compare the sixteen pattern cells. */
int far SamePattern(char far *left, char far *right)
{
    int i;

    i = 0;
    do {
        if ((*(char far *)(left + i)) != (*(char far *)(right + i))) {
            return 0;
        }
        i++;
    } while (i < 16);
    return 1;
}
