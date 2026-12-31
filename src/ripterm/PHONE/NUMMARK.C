/* Count marked. */

extern char Marked[];  /* Marked shared across routines */

/* Count marked. */
int far CountMarked(void)
{
    int i, j;

    i = 0;
    j = 0;
    do {
        if ((Marked[j]) != 0) {
            i++;
        }
        j++;
    } while (j < 100);
    return i;
}
