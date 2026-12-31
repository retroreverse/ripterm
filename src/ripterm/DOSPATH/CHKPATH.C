/* Check the file name against the DOS character device chain. */

#include <dos.h>
#include <dir.h>
#include <mem.h>
#include <string.h>

typedef struct device {
    struct device *next;
    unsigned attr;
    unsigned strategy, handler;
    char name[8];
} Device;

extern void far TrimRight(char *);

int far CheckPath(char *path)
{
    char *volatile list;
    Device *dev;
    struct SREGS segs;
    char name[10], file[10];
    union REGS regs;

    fnsplit(path, 0, 0, file, 0);
    strupr(file);
    regs.x.ax = 0x5200;
    intdosx(&regs, &regs, &segs);
    if (list = MK_FP(segs.es, regs.x.bx)) {
        dev = (Device *)(list + 34);
        do {
            if (dev->attr & 0x8000) {
                setmem(name, 9, 0);
                movmem(dev->name, name, 8);
                TrimRight(name);
                if (!stricmp(name, file))
                    return 1;
            }
            dev = dev->next;
        } while (FP_OFF(dev) != 0xffff);
    }
    return 0;
}
