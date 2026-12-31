/* Yield windows. */

extern int far int86();

/* Local call target for BCC. The object joiner resolves HasWindows in its own module. */
int far HasWindows() { }

/* Yield windows. Calls HasWindows. */
void far YieldWindows(void)
{
    char regs[16];  /* Regs */

    if (HasWindows()) {
        (*(int *)regs) = 5760;
        int86(47, regs, regs);
    }
}
