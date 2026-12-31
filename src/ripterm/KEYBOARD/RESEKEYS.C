/* Reset keys. */

extern int BreakCheck;  /* Break check shared across routines */
extern int BreakHook;  /* Shared by ResetKeys and SetBreak */
extern int far int86();
extern int far RemoveIrq();

/* Local call target for BCC. The object joiner resolves SetBreak in its own module. */
int far SetBreak() { }

/* Reset keys. Calls SetBreak and RemoveIrq. */
int far ResetKeys(int value)
{
    char regs[16];  /* Regs */

    switch (value) {
    case 0:
        SetBreak();
        break;
    case 1:
        if (!BreakHook) {
            break;
        }
        RemoveIrq(27);
        RemoveIrq(35);
        BreakHook = 0;
        BreakCheck = 1;
        break;
    case 2:
        (*(char *)(regs + 1)) = 51;
        (*(char *)regs) = 0;
        int86(33, regs, regs);
        return (*(unsigned char *)(regs + 6));
    default:
        return -7;
    }
    return 0;
}
