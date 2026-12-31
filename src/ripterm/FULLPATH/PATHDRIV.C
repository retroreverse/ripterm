/* Isolate the drive letter and colon. */

#include <string.h>

int PathDrive(char *path, char *drive, int size)
{
    char *dest = drive;
    char *colon;
    int len;

    if ((colon = strchr(path, ':')) != 0) {
        len = colon - path + 1;
        if (len != 2 || len + 1 > size)
            return -1;
        while (len-- > 0)
            *dest++ = *path++;
    } else if (size < 1)
        return -1;
    *dest = 0;
    strupr(drive);
    return dest - drive;
}
