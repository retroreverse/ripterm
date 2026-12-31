/* Marked entry. */

extern char Marked[];  /* Marked shared across routines */

/* Determine the marked entry. */
int far MarkedEntry(int entry)
{
    int i, j;

    i = 0;
    j = 0;
    do {
        if ((Marked[j]) != 0 && (i++) == entry) {
            return j;
        }
        j++;
    } while (j < 100);
    return 0;
}
