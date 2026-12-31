/* Copy a data file and carry its DOS date and time across. */

#include <stdio.h>
#include <io.h>
#include <dos.h>
#include <conio.h>

extern unsigned MessageBuf, MessageSeg;
extern char MovedataTxtDeviceName[], MovedataTxtRb[], MovedataTxtCantRead[];
extern char MovedataTxtWb[], MovedataTxtCantWrite[];
extern char MovedataFmtReadErrorCurD[], MovedataFmtWriteErrorCurD[];
extern int far CheckPath();
extern void far NeedMemory();

int far CopyFile(char far *source, char far *dest)
{
    int size, ok = 1;
    FILE far *in, far *out;
    long length, block, blocks;
    int tail;
    unsigned date, time;

    NeedMemory();
    if (CheckPath(source)) {
        cprintf(MovedataTxtDeviceName);
        return 0;
    }
    if (CheckPath(dest)) {
        cprintf(MovedataTxtDeviceName);
        return 0;
    }
    if (!(in = fopen(source, MovedataTxtRb))) {
        cprintf(MovedataTxtCantRead);
        return 0;
    }
    if (!(out = fopen(dest, MovedataTxtWb))) {
        cprintf(MovedataTxtCantWrite);
        fclose(in);
        return 0;
    }
    if ((length = filelength(fileno(in))) > 2048) {
        blocks = length / 2048 + 1;
        size = 2048;
        tail = length % 2048;
    } else {
        size = length;
        tail = length;
        blocks = 1;
    }
    for (block = 0; block < blocks; block++) {
        if (fread(MK_FP(MessageSeg, MessageBuf), size, 1, in) != 1) {
            ok = 0;
            cprintf(MovedataFmtReadErrorCurD, size);
        } else if (fwrite(MK_FP(MessageSeg, MessageBuf), size, 1, out) != 1) {
            ok = 0;
            cprintf(MovedataFmtWriteErrorCurD, size);
        }
        if (blocks - 2 == block)
            size = tail;
        else
            size = 2048;
    }
    _dos_getftime(fileno(in), &date, &time);
    _dos_setftime(fileno(out), date, time);
    fclose(in);
    fclose(out);
    if (!ok)
        unlink(dest);
    return ok;
}
