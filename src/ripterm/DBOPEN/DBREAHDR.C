/* Database read header. */

extern int DbError;  /* Database error shared across routines */
extern long far lseek();
extern long far malloc();
extern int far strlen();
extern int far read();

/* Read database header. Uses lseek and strlen. */
int far DbReadHeader(char far *db)
{
    int i;
    int temp;
    long offset;  /* Displacement */

    if ((lseek((*(int far *)(db + 8)), 0L, 0)) == (-1L) || (read((*(int far
        *)(db + 8)), (char far *)&temp, 2)) != 2 || (read((*(int far *)(db +
        8)), db + 10, 2)) != 2) {
    resume:;
        DbError = 7;
        return -1;
    }
    if (!((*(long far *)(db + 12)) = malloc(((*(int far *)(db + 10)) + 1) <<
        2)) || !((*(long far *)(db + 16)) = malloc(temp))) {
        DbError = 5;
        return -1;
    }
    if ((read((*(int far *)(db + 8)), (*(long far *)(db + 16)), temp)) !=
        temp) {
        goto resume;
    }
    (*(long far *)(db + 20)) = (long)(unsigned)(temp + 4);
    offset = (*(long far *)(db + 16));
    i = 0;
    while ((*(int far *)(db + 10)) > i) {
        (*(int *)(char *)&offset) += (strlen(((*(long far *)((*(char far *
            far *)(db + 12)) + (i << 2))) = offset))) + 1;
        i++;
    }
    (*(long far *)((*(char far * far *)(db + 12)) + (i << 2))) = 0L;
    return 1;
}
