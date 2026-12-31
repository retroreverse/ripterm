/* Format a long with commas in one of four work buffers. */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern char CommandsFmtLd[], CommaNumberBuf[][26];  /* Used together in CommaNumber */
extern int CommaNumberValue;  /* Referenced by CommaNumber */

/* Format a long with commas in one of four work buffers. Uses sprintf and isdigit. */
char *far CommaNumber(long value)
{
    char *result, *out, *p;  /* Passed to strrev, Output */
    char temp[20];
    int digits = 0;  /* Digits */

    sprintf(temp, CommandsFmtLd, value);
    result = out = CommaNumberBuf[CommaNumberValue];
    if (++CommaNumberValue == 4)
        CommaNumberValue = 0;
    strrev(p = temp);
    while (*p) {
        *out = *p;
        p++;
        out++;
        if (++digits == 3 && isdigit(*p)) {
            *out++ = ',';
            digits = 0;
        }
    }
    *out = 0;
    strrev(result);
    return result;
}
