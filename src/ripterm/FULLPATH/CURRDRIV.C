/* Supply the current drive for an empty drive name. */

#include <string.h>
#include <dir.h>

int CurrentDrive(char *drive, char *out, register int size)
{
    char *dest;
    int disk;
    int len;

    if (size < 3)
        return -1;
    if (*drive) {
        len = strlen(drive);
        if (len + 1 > size)
            return -1;
        strcpy(out, drive);
        return len;
    }
    dest = out;
    disk = getdisk();
    *dest++ = 'A' + disk;
    *dest++ = ':';
    *dest = 0;
    return dest - out;
}
