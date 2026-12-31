/* Expand control characters in the host string. */

#include <dos.h>
#include <ctype.h>

extern unsigned HostBuffer, HostBufSeg;  /* Used together in CopyEntries */
extern void far setmem(int, int, int, char);

/* Expand control characters in the host string. Uses setmem and toupper. */
char far *UpperHost(char far *text)
{
    char far *out;  /* Result from MK_FP */

    setmem(HostBuffer, HostBufSeg, 4096, 0);
    out = MK_FP(HostBufSeg, HostBuffer);
    **(char far **)&HostBuffer = 0;
    for (; *text != 0; *out = 0) {
        if (*text != '^' && *text != 96)
            goto copy;
        if (text[1] == 0)
            goto copy;
        if ((text[1] == '^' && *text == '^') ||
            (text[1] == 96 && *text == 96)) {
            *out++ = text[1] == '^' ? '^' : 96;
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
    *out = 0;
    return MK_FP(HostBufSeg, HostBuffer);
}
