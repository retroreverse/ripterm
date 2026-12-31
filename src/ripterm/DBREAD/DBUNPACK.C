/* Point each field at its string in the record buffer. */

/* Handle unpack in the record database. Called by DbLoad and DbRead. */
void far DbUnpack(char far *buffer, int length, char far *fields, int count)
{
    int i;

    i = 0;
    if (i < count) {
        do {
            if (length <= 0) {
                goto resume;
            }
            (*(long far *)(fields + (i << 2))) = (*(long *)&buffer);
            while ((*(char far *)buffer) != 0) {
                (*(int *)(char *)&buffer)++;
                length--;
            }
            (*(int *)(char *)&buffer)++;
            length--;
            i++;
        } while (i < count);
    }
    while (i <= count) {
        (*(long far *)(fields + (i << 2))) = 0L;
        i++;
    resume:;
    }
}
