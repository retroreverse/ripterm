/* Locate a command and skip its one or two character name. */

#include <ctype.h>

extern char far *RipSyntax[];  /* Referenced by FindOpcode */

/* Locate a command and skip its one or two character name. Calls isdigit. */
int far FindOpcode(char far *line, char far **args, char far **syntax)
{
    int i;

    *syntax = 0;
    if (*line == '|') {
        line++;
        for (i = 0; i < 62; i++) {
            if (*RipSyntax[i] == *line) {
                if (isdigit(*line)) {
                    if (line[1] == RipSyntax[i][1]) {
                        *syntax = RipSyntax[i] + 2;
                        *args = line + 2;
                        return i;
                    } else
                        continue;
                }
                *syntax = RipSyntax[i] + 1;
                *args = line + 1;
                return i;
            }
        }
    }
    return -1;
}
