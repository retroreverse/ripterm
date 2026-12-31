/* Split the field at the first two separators. */

#include <string.h>

extern char FindFieldFlag[], RipfieldTxtText[];

void far FindField(char *text, char **first, char **second, char **third)
{
    char *p;

    *first = *second = *third = FindFieldFlag;
    if (text && !!*text && (p = strstr(*first = text, RipfieldTxtText))) {
        *p = 0;
        p += 2;
        if (p = strstr(*second = p, RipfieldTxtText)) {
            *p = 0;
            p += 2;
            if (*p)
                *third = p;
        }
    }
}
