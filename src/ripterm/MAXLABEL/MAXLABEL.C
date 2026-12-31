/* Measure captions without counting accelerator marks. */

extern int far strlen();
extern int far CountChar(char far *, char);

int far MaxLabel(int count, char far *labels)
{
    int i, j;
    int length;

    i = 0;
    j = 0;
    for (; j < count; j++) {
        length = (strlen((*(long far *)(labels + (j << 2))))) -
            (CountChar((char far *)(*(long far *)(labels + (j << 2))),
            (char)126));
        if (length > i) {
            i = length;
        }
    }
    return i;
}
