/* Extract the filename without its extension. */

#include <string.h>

extern char FullpathTxtText4[], FullpathTxtDot2[];  /* Used together in PathDir */

/* Extract the filename without its extension. Uses strchr and strupr. */
int PathDir(char *path, char *name, int size)
{
    char *p;
    int len;  /* Result from strlen */

    if (size < 1)
        return -1;
    if ((p = strchr(path, ':')) != 0)
        path = ++p;
    if ((p = strrchr(path, '\\')) != 0)
        path = ++p;
    if (!strcmp(path, FullpathTxtText4) || !strcmp(path, FullpathTxtDot2)) {
        *name = 0;
        return 0;
    }
    if ((p = strrchr(path, '.')) != 0)
        len = p - path;
    else
        len = strlen(path);
    if (len > 8 || len + 1 > size)
        return -1;
    if (len)
        strncpy(name, path, len);
    name[len] = 0;
    strupr(name);
    return len;
}
