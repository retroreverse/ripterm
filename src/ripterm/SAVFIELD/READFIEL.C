/* Read field. */

extern int far farfree();
extern long far GetMemory();
extern int far read();

/* Read field. Calls GetMemory. */
int far ReadField(int src, char far *dest)
{
    int temp;
    long offset;  /* Result from GetMemory */

    offset = 0L;
    if (!(*(long far *)dest)) {
        return 1;
    }
    if ((read(src, (char far *)&temp, 2)) != 2 || !(offset = GetMemory(temp))
        || (read(src, offset, temp)) != temp) {
        if (offset) {
            farfree(offset);
        }
    } else {
        (*(long far *)dest) = offset;
        return 1;
    }
    (*(long far *)dest) = 0L;
    return 0;
}
