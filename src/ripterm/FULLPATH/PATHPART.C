/* Copy the directory portion of a DOS pathname. */

#include <string.h>

extern char FullpathTxtText[], FullpathTxtDot[];  /* Used together in PathParts */

/* Copy the directory portion of a DOS pathname. Uses strchr and strupr. */
int PathParts(char *path, char *dir, int size)
{
    char *dest = dir;  /* Destination address */
    char *colon, *end;  /* Result from strchr, Result from strrchr */
    int len;  /* Data length */

    if ((colon = strchr(path, ':')) != 0)
        path = ++colon;
    if ((end = strrchr(path, '\\')) != 0) {
        end++;
        if (!strcmp(end, FullpathTxtText))
            end += 2;
        else if (!strcmp(end, FullpathTxtDot))
            end++;
        len = end - path + 1;
        if (len + 1 > size || len > 64)
            return -1;
        while (path < end)
            *dest++ = *path++;
    } else if (size < 1)
        return -1;
    *dest = 0;
    strupr(dir);
    return dest - dir;
}
