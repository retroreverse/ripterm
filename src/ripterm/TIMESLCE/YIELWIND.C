/* Yield windows. */

extern int far int86();

int far HasWindows() { }

void far YieldWindows(void)
{
    char regs[16];

    if (HasWindows()) {
        (*(int *)regs) = 5760;
        int86(47, regs, regs);
    }
}
