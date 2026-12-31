/* Expand host variables and skip script names. */

#include <string.h>

extern int far ParseVar();
extern int far NextToken();
extern char far *ExpandVar();

/* Expand host variables and skip script names. Uses NextToken and ExpandVar. */
char far *ExpandHost(char far *text, char far *dest, int limit)
{
    int used = 0;  /* Used */
    char far *start;  /* Value returned to the caller */
    char far *value;  /* Result from ExpandVar */
    char far *name;  /* Passed to strlen */
    volatile int length;  /* Result from strlen */

    if (!text || !dest)
        return 0;
    start = dest;
    while (*text != 0 && used < limit) {
        if (*text == '$') {
            if (NextToken(text, &name)) {
                text += strlen(name) + 3;
                continue;
            }
            if (ParseVar(text, &name)) {
                value = ExpandVar(name);
                length = strlen(name);
                if (!value) {
                    *dest++ = '$';
                    used++;
                    while (*name != 0 && used < limit) {
                        *dest++ = *name++;
                        used++;
                    }
                    if (used < limit) {
                        *dest++ = '$';
                        used++;
                    } else {
                        *dest = 0;
                        text += length + 2;
                        continue;
                    }
                } else {
                    while (*value != 0 && used < limit) {
                        *dest++ = *value++;
                        used++;
                    }
                }
                *dest = 0;
                text += length + 2;
                continue;
            }
        }
        *dest++ = *text++;
        *dest = 0;
        used++;
    }
    *dest = 0;
    return start;
}
