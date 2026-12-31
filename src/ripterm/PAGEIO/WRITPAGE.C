/* Write a full index page at its file position. */

extern long far lseek();
extern int far write();

/* Write a full index page at its file position. Calls lseek and write. */
int far WritePage(int handle, long page, int size, long buffer)
{
    long offset;  /* Displacement */

    offset = (page * ((long)size));
    if ((lseek(handle, offset, 0)) != offset) {
        return -1;
    }
    if ((write(handle, buffer, size)) != size) {
        return -1;
    }
    return 1;
}
