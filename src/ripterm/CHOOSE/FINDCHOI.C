/* Find choice. */

/* Find choice. Called by Choose. */
int far FindChoice(int value, char far *dest, char limit)
{
    int i;

    i = 0;
    while (i < value) {
        if (limit != 0 && (*(char far *)(dest + i)) != 0 && (*(char far
            *)(dest + i)) == limit) {
            return i;
        }
        i++;
    }
    return -1;
}
