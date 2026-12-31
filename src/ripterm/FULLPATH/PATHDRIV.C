/* Isolate the drive letter and colon. */

#include <string.h>

/* Isolate the drive letter and colon. Calls strchr and strupr. */
int PathDrive(char *path, char *drive, int size)
{
    char *dest = drive;  /* Destination address */
    char *colon;  /* Result from strchr */
    int len;  /* Data length */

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
