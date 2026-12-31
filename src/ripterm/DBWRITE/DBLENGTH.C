/* Database lengths. */

extern unsigned far strlen();

void far DbLengths(char far *fields, int count, char far *lengths)
{
    int i;

    i = 0;
    while (i < count) {
        (*(int far *)(lengths + (i << 1))) = (strlen((*(long far *)(fields +
            (i << 2))))) + 1;
        i++;
    }
}
