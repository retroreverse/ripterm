/* Resolve a directory relative to the given drive. */

#include <string.h>
#include <dir.h>

extern char FullpathTxtText2[], FullpathTxtText3[];  /* Used together in CurrentDir */

/* Resolve a directory relative to the given drive. Uses strlen and strncpy. */
int CurrentDir(char *drive, char *path, char *dir, int size)
{
    char *end;  /* End */
    char current[68];  /* Passed to strlen */
    int len, prefix, disk;  /* Result from strlen, Prefix, Passed to getcurdir */

    len = strlen(path);
    if (*path == '\\') {
        if (len + 1 > size)
            return -1;
        strcpy(dir, path);
        return len;
    }
    current[0] = '\\';
    if (*drive)
        disk = *drive - 'A' + 1;
    else
        disk = 0;
    if (getcurdir(disk, current + 1) == -1)
        return -1;
    end = current + strlen(current) - 1;
    if (*end != '\\')
        *++end = '\\';
    for (;;) {
        if (!strncmp(path, FullpathTxtText2, 2)) {
            path += 2;
            len -= 2;
        } else if (!strncmp(path, FullpathTxtText3, 3)) {
            path += 3;
            len -= 3;
            if (--end < current)
                return -1;
            while (*end != '\\')
                end--;
        } else
            break;
    }
    prefix = end - current + 1;
    if (prefix + len + 1 > size)
        return -1;
    strncpy(dir, current, prefix);
    strcpy(dir + prefix, path);
    return prefix + len;
}
