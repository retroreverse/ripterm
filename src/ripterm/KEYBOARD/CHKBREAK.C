/* Check break. */

extern int BreakCheck;
extern int far int86();

void far CheckBreak(void)
{
    char regs[16];

    if (BreakCheck) {
        (*(char *)(regs + 1)) = 11;
        int86(33, regs, regs);
    }
}
