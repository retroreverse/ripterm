/* Format a long with commas in one of four work buffers. */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern char CommandsFmtLd[], CommaNumberBuf[][26];
extern int CommaNumberValue;

char *far CommaNumber(long value)
{
    char *result, *out, *p;
    char temp[20];
    int digits = 0;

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
