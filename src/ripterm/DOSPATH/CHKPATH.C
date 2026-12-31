/* Check the file name against the DOS character device chain. */

#include <dos.h>
#include <dir.h>
#include <mem.h>
#include <string.h>

typedef struct device {
    struct device *next;  /* Link to the next entry */
    unsigned attr;  /* Display attribute */
    unsigned strategy, handler;  /* Strategy, Handler */
    char name[8];  /* Name string */
} Device;

extern void far TrimRight(char *);

/* Check the file name against the DOS character device chain. */
int far CheckPath(char *path)
{
    char *volatile list;  /* Result from MK_FP */
    Device *dev;  /* Passed to FP_OFF */
    struct SREGS segs;  /* Segs */
    char name[10], file[10];  /* Passed to setmem, Passed to strupr */
    union REGS regs;  /* Passed to intdosx */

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
