/* DOS environment test. */

#include <dos.h>

extern int DosEnvironmentData;  /* Referenced by DosEnvironment */
extern unsigned char far *DosEnvironmentValue;  /* Referenced by DosEnvironment */

/* DOS environment. Return DosEnvironmentData. */
int far DosEnvironment(void)
{
    union REGS regs;  /* Regs */
    struct SREGS sregs;  /* Sregs */

    if (DosEnvironmentData == -1) {
        DosEnvironmentData = 0;
        regs.x.bx = 0xffff;
        regs.h.ah = 0xc0;
        int86x(0x15, &regs, &regs, &sregs);
        if (regs.x.cflag != 0)
            return 0;
        DosEnvironmentValue =
            (unsigned char far *)(((unsigned long)sregs.es << 16) +
                                  regs.x.bx);
        DosEnvironmentValue += 5;
        DosEnvironmentData = (*DosEnvironmentValue & 2) ? 1 : 0;
    }
    return DosEnvironmentData;
}
