/* Read a full index page at its file position. */

extern long far lseek();
extern int far read();

/* Read a full index page at its file position. Calls lseek and read. */
int far ReadPage(int handle, long page, int size, long buffer)
{
    long offset;  /* Displacement */

    offset = (page * ((long)size));
    if ((lseek(handle, offset, 0)) != offset) {
        return -1;
    }
    if ((read(handle, buffer, size)) != size) {
        return -1;
    }
    return 1;
}
