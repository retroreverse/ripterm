/* Write the signed record length at the given offset. */

extern int DbError;
extern long far lseek();
extern int far write();

int far DbWriteSize(int handle, long position, int length)
{
    if ((lseek(handle, position, 0)) == (-1L)) {
    resume:;
        DbError = 7;
        return -1;
    }
    if ((write(handle, (char far *)&length, 2)) != 2) {
        goto resume;
    }
    return 1;
}
