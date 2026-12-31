/* Polyline. */

extern int far line();

/* Handle polyline. Calls line. */
void far Polyline(int value, char far *dest)
{
    int value2, pos, k;  /* Passed to line, Current position */

    value2 = (*(int far *)(dest + 2));
    pos = (*(int far *)(dest + 4));
    k = 1;
    while (k < value) {
        line(value2, pos, (*(int far *)(dest + (((k << 1) + 1) << 1))),
            (*(int far *)(dest + (((k << 1) + 2) << 1))));
        value2 = (*(int far *)(dest + (((k << 1) + 1) << 1)));
        pos = (*(int far *)(dest + (((k << 1) + 2) << 1)));
        k++;
    }
}
