/* Set break. */

extern int BreakCheck;
extern int BreakHook;
extern int OldBreak;
extern char SetBreakValue[];
extern char BreakCount[];
extern int far int86();
extern int far InstallIrq();
extern int far CountBreak();
extern int far RestoreBreak();

void far SetBreak(void)
{
    char regs[16];

    if (!BreakHook) {
        InstallIrq(27, CountBreak, 0L, BreakCount, RestoreBreak, 0, 0, 0);
        InstallIrq(35, CountBreak, 0L, SetBreakValue, 0L, 0, 0, 0);
        BreakHook = 1;
        BreakCheck = 0;
        (*(int *)regs) = 13056;
        int86(33, regs, regs);
        OldBreak = (*(unsigned char *)(regs + 6));
        (*(int *)regs) = 13057;
        (*(char *)(regs + 6)) = 0;
        int86(33, regs, regs);
    }
}
