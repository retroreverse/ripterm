/* Copy the extension including its leading dot. */

#include <string.h>

/* Copy the extension including its leading dot. Uses strlen and strupr. */
int PathFile(char *path, char *ext, int size)
{
    char *p;
    int len;  /* Result from strlen */

    if (size < 1)
        return -1;
    *ext = 0;
    len = 0;
    for (p = path + strlen(path) - 1; p > path; p--) {
        if (*p == '\\' || *p == ':')
            return 0;
        if (*p == '.') {
            len = strlen(p);
            if (len == 1)
                return 0;
            if (len > 4 || len + 1 > size)
                return -1;
            strcpy(ext, p);
            break;
        }
    }
    strupr(ext);
    return len;
}
