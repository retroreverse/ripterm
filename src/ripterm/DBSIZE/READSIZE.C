/* Database read size. */

extern int DbError;  /* Database error shared across routines */
extern long far lseek();
extern int far read();

/* Read database size. Calls lseek and read. */
int far DbReadSize(int handle, long position, char far *length)
{
    if ((lseek(handle, position, 0)) == (-1L)) {
    resume:;
        (*(int far *)length) = 0;
        DbError = 7;
        return -1;
    }
    if ((read(handle, length, 2)) != 2) {
        goto resume;
    }
    return 1;
}
