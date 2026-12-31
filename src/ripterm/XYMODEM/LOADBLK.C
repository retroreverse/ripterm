/* Load block. */

extern unsigned far fread();

/* Load block. Calls fread. */
int far LoadBlock(char far *transfer)
{
    int value, j;  /* Result from fread */

    (*(int far *)(transfer + 50)) = 128;
    if (((*(long far *)(transfer + 16)) - (*(long far *)(transfer + 12))) >
        896L && (*(char far *)(transfer + 64)) != 0) {
        (*(int far *)(transfer + 50)) = 1024;
    }
    value = fread((*(long far *)(transfer + 32)), 1, (*(int far *)(transfer +
        50)), (*(long far *)(transfer + 36)));
    if (!value) {
        (*(int far *)(transfer + 50)) = 0;
        return 0;
    }
    if ((*(int far *)(transfer + 50)) > value) {
        j = value;
        while ((*(int far *)(transfer + 50)) > j) {
            (*(char far *)((*(char far * far *)(transfer + 32)) + j)) = 0;
            j++;
        }
    }
    (*(int far *)(transfer + 54)) = (*(int far *)(transfer + 8)) & 255;
    (*(long far *)(transfer + 8)) += 1L;
    (*(long far *)(transfer + 12)) += (long)value;
    return 1;
}
