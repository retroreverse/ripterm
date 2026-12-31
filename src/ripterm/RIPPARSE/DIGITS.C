/* Read a fixed-width, repeating or text field. */

#include <ctype.h>

/* Read a fixed-width, repeating or text field. Calls isdigit. */
int far ScanDigits(char far **syntax, int far *width)
{
    char far *p = *syntax;

    if (isdigit(*p)) {
        *width = *p - '0';
        p++;
        if (!!*p && *p == '#') {
            *syntax = p + 1;
            return 0;
        }
    } else if (*p++ == '+') {
        *width = -1;
        if (isdigit(*p)) {
            *width = *p - '0';
            p++;
            if (*p++ == '#') {
                *syntax = p;
                return 2;
            } else {
                return -1;
            }
        } else {
            p++;
            *syntax = p;
            return 1;
        }
    }
    return -1;
}
