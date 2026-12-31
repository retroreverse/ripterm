/* Capitalize a directory and supply the trailing backslash. */

#include <string.h>

extern char OptTxtBackslash[];  /* Display text for EndSlash */

/* Capitalize a directory and supply the trailing backslash. Called by GetOptions and
   PutOptions. */
void EndSlash(char *dir)
{
    int len = strlen(dir);  /* Result from strlen */

    strupr(dir);
    if (!len || len >= 60 || dir[len - 1] == ':')
        return;
    if (dir[len - 1] != '\\')
        strcat(dir, OptTxtBackslash);
}
