/* Reset keys. */

extern int BreakCheck;
extern int BreakHook;
extern int far int86();
extern int far RemoveIrq();

int far SetBreak() { }

int far ResetKeys(int value)
{
    char regs[16];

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
