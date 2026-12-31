/* First leaf position. */

/* Handle head in the index tree. Called by IxStep. */
int far IxHead(char far *index)
{
    char far *file;  /* File reference */

    file = (*(char far * far *)(index + 4));
    if (!(*(long far *)(file + 2))) {
        (*(int far *)(index + 12)) = -3;
        (*(long far *)(index + 14)) = -1L;
        (*(int far *)(index + 18)) = -1;
        return -3;
    }
    (*(int far *)(index + 12)) = 1;
    (*(long far *)(index + 14)) = (*(long far *)(file + 10));
    (*(int far *)(index + 18)) = 0;
    return 1;
}
