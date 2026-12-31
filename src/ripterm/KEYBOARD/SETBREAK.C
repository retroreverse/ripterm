/* Set break. */

extern int BreakCheck;  /* Break check shared across routines */
extern int BreakHook;  /* Shared by ResetKeys and SetBreak */
extern int OldBreak;  /* Shared by RestoreBreak and SetBreak */
extern char SetBreakValue[];  /* Referenced by SetBreak */
extern char BreakCount[];  /* Referenced by SetBreak */
extern int far int86();
extern int far InstallIrq();
extern int far CountBreak();
extern int far RestoreBreak();

/* Set break. Calls InstallIrq. */
void far SetBreak(void)
{
    char regs[16];  /* Regs */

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
