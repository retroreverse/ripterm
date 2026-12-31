/* Index header sum. */

/* Handle header sum in the index tree. */
int far IxHeaderSum(char far *buffer, int length)
{
    int i, j;

    i = 0;
    j = 0;
    while (j < length) {
        i ^= (*(int far *)buffer);
        (*(int *)(char *)&buffer) += 2;
        j++;
    }
    return i;
}
