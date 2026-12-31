/* Decode the numeric fields and optional text of a RIP command. */

#include <ctype.h>

extern int far *RipArgs;  /* RIP arguments shared across routines */
extern char far *RipText;  /* RIP text shared across routines */
extern int RipArgCount;  /* Shared by ParseRip and RipCommand */
extern void far setmem(char far *, int, char);
extern int far strncpy();
extern long far strtol();

/* Local call target for BCC. The object joiner resolves FindOpcode in its own module. */
int far FindOpcode() {}
/* Local call target for BCC. The object joiner resolves ScanDigits in its own module. */
int far ScanDigits() {}

/* Decode the numeric fields and optional text of a RIP command. Called by RipCommand. */
int far ParseRip(char far *line)
{
    int kind, i, length;  /* Result from ScanDigits, Data length */
    int command, width, repeat = 0;  /* Result from FindOpcode, Horizontal extent, Repeat */
    char far *syntax;  /* Passed to ScanDigits */
    char far *p;
    char field[12];  /* Passed to setmem */

    if ((command = FindOpcode(line, &p, &syntax)) == -1)
        return -1;
    RipArgCount = 0;
    *RipText = 0;
    do {
        if (!repeat && (kind = ScanDigits(&syntax, &width)) == -1)
            break;
        if (!kind) {
            if (*p == '-' || isdigit(*p) || isalpha(*p)) {
                setmem(field, 11, 0);
                strncpy(field, p, width);
                for (i = 0; i < width; i++) {
                    if ((i > 0 && field[i] == 0) || (i > 0 && field[i] == '|'))
                        break;
                    if (field[i] != '-' && isdigit(field[i]) == 0 &&
                        isalpha(field[i]) == 0)
                        return -1;
                    p++;
                }
                if (RipArgCount < 511) {
                    RipArgs[RipArgCount] = strtol(field, 0L, 36);
                    RipArgCount++;
                }
                if (repeat && (*p == 0 || *p == '|'))
                    break;
            } else
                return -1;
        } else if (kind == 2) {
            kind = 0;
            repeat = 1;
        } else if (kind == 1) {
            length = 0;
            if (!*p || *p == '|') {
                RipText[0] = ' ';
                RipText[1] = 0;
                break;
            }
            while (*p != 0) {
                if (*p == '|') {
                    if (p[-1] != '\\')
                        break;
                    if (length < 1023) {
                        RipText[length++] = *p++;
                        RipText[length] = 0;
                    } else {
                        while (*p != 0) {
                            if (*p == '|') {
                                if (p[-1] != '\\')
                                    break;
                                p++;
                            }
                            p++;
                        }
                        break;
                    }
                } else if (length < 1023) {
                    RipText[length++] = *p++;
                    RipText[length] = 0;
                } else {
                    while (*p != 0) {
                        if (*p == '|') {
                            if (p[-1] != '\\')
                                break;
                            p++;
                        }
                        p++;
                    }
                    break;
                }
            }
            break;
        }
    } while (kind != -1);
    return command;
}
