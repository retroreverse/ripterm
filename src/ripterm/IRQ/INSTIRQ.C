/* Install IRQ. */

#include <dos.h>
#include <mem.h>

#pragma option -a-

typedef struct {
    void (far *oldVec)(void);  /* Old vec callback */
    long unused1;  /* Unused 1 */
    void (far *handler)(void);  /* Handler callback */
    long unused2;  /* Unused 2 */
    void far *arg;  /* Argument */
    long unused3;  /* Unused 3 */
    void (far *cleanup)(void);  /* Cleanup callback */
    int vector;  /* Vector */
    int savedMask;  /* Saved mask */
    int pic1;  /* Pic 1 */
    int pic2;  /* Pic 2 */
    int mask;  /* Bit selection mask */
    int active;  /* Active */
    int count;  /* Element count */
} IrqSlot;

#pragma option -a.

extern IrqSlot far IrqTable[];  /* IRQ table shared across routines */
extern int InstallIrqValue;  /* Referenced by InstallIrq */
extern void (far *IrqVector0[])(void);

int far atexit(void (far *func)(void));
void far ReleaseIrqs(void);
void far ResetKeys(int mode);
int far PortIn(int port);
void far PortOut(int port, int val);

/* Install IRQ. Uses ResetKeys and PortOut. */
int far InstallIrq(int vector, void (far *handler)(void), long unused,
                   void far *arg, void (far *cleanup)(void),
                   int pic1, int pic2, int mask)
{
    union REGS regs;  /* Regs */
    struct SREGS sregs;  /* Passed to memset */
    int idx;
    int cur;  /* Result from PortIn */

    (void)unused;
    if (InstallIrqValue) {
        InstallIrqValue = 0;
        atexit(ReleaseIrqs);
        if (vector != 0x1b && vector != 0x23)
            ResetKeys(0);
    }
    for (idx = 0; idx < 8; idx++) {
        if (IrqTable[idx].vector == vector)
            return -39;
    }
    for (idx = 0; idx < 8; idx++) {
        if (IrqTable[idx].vector == 0) {
            IrqTable[idx].handler = handler;
            IrqTable[idx].arg = arg;
            IrqTable[idx].unused3 = 0;
            IrqTable[idx].cleanup = cleanup;
            IrqTable[idx].pic1 = pic1;
            IrqTable[idx].pic2 = pic2;
            IrqTable[idx].mask = mask;
            IrqTable[idx].vector = vector;
            IrqTable[idx].active = 0;
            IrqTable[idx].count = 0;
            regs.h.al = (unsigned char)vector;
            regs.h.ah = 0x35;
            memset(&sregs, 0, 8);
            int86x(0x21, &regs, &regs, &sregs);
            IrqTable[idx].oldVec =
                (void (far *)(void))(((unsigned long)sregs.es << 16) +
                                     regs.x.bx);
            regs.h.al = (unsigned char)vector;
            regs.h.ah = 0x25;
            memset(&sregs, 0, 8);
            sregs.ds = FP_SEG(IrqVector0[idx]);
            regs.x.dx = FP_OFF(IrqVector0[idx]);
            int86x(0x21, &regs, &regs, &sregs);
            if (pic2) {
                cur = PortIn(pic2 + 1);
                IrqTable[idx].savedMask = cur & mask;
                PortOut(pic2 + 1, cur & ~mask);
            } else if (pic1) {
                cur = PortIn(pic1 + 1);
                IrqTable[idx].savedMask = cur & mask;
                PortOut(pic1 + 1, cur & ~mask);
            }
            return 0;
        }
    }
    return -38;
}
