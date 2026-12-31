/* Capitalize a directory and supply the trailing backslash. */

#include <string.h>

extern char OptTxtBackslash[];

void EndSlash(char *dir)
{
    int len = strlen(dir);

    strupr(dir);
    if (!len || len >= 60 || dir[len - 1] == ':')
        return;
    if (dir[len - 1] != '\\')
        strcat(dir, OptTxtBackslash);
}
