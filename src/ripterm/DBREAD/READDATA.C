/* Skip the record length before reading field data. */

extern int DbError;
extern long far lseek();
extern int far read();

int far DbReadData(int handle, long position, int length, long buffer)
{
    int result;

    if ((lseek(handle, (position + 2L), 0)) == (-1L)) {
    resume:;
        DbError = 7;
        return -1;
    }
    if ((result = read(handle, buffer, length)) != length) {
        goto resume;
    }
    return result;
}
