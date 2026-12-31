/* Print scrollback lines until stopped by Escape. */

#include <string.h>
#include <bios.h>

typedef struct {
    long number;  /* Entry number */
    char far *text;  /* Text buffer */
} Line;

typedef struct Entry {
    struct Entry far *next, far *prev;  /* Link to the next entry, Link to the preceding entry */
    Line far *line;  /* Current line */
} Entry;

extern int KeyCode;  /* Key code shared across routines */

/* Print scrollback lines until stopped by Escape. Uses bioskey and output. */
int far OutputHistory(int (far *output)(int), Entry far *entry, long count)
{
    int i, ok = 1;  /* Value returned to the caller */
    long row;
    int length;  /* Result from strlen */
    Line far *line;  /* Current line */

    for (row = 0; row < count && entry; ++row) {
        if (((KeyCode = bioskey(1)) & 255) == 27) {
            bioskey(0);
            return 0;
        }
        line = entry->line;
        if (entry->line && line->text) {
            length = strlen(line->text);
            for (i = 0; i < length; i++) {
                if (!output(line->text[i])) {
                    ok = 0;
                    break;
                }
            }
            if (!output(10)) {
                ok = 0;
                break;
            }
        }
        entry = entry->next;
        if (!entry)
            break;
    }
    return ok;
}
