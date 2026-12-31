/* Fold caret sequences into control characters in a reply. */

#include <dos.h>
#include <ctype.h>

extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern void far setmem(char far *, int, char);

/* Fold caret sequences into control characters in a reply. */
char far *FoldReply(char far *text)
{
    int used = 0, limit;  /* Used */
    char far *out;  /* Output */
    char far *buffer;  /* Result from MK_FP */

    buffer = MK_FP(HostBufSeg, HostBuffer);
    limit = 2005;
    setmem(buffer, limit + 1, 0);
    out = buffer;
    for (; *text != 0 && used < limit; used++) {
        if (*text != '^' || text[1] == 0)
            goto copy;
        if (text[1] == '^') {
            *out++ = '^';
            text += 2;
            continue;
        }
        if (isalpha(text[1])) {
            *out++ = toupper(text[1]) - 64;
            text += 2;
            continue;
        }
        if (text[1] >= '[' && text[1] <= '_') {
            *out++ = text[1] - 64;
            text += 2;
            continue;
        }
    copy:
        *out++ = *text++;
    }
    return buffer;
}
