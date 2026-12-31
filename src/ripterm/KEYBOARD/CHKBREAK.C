/* Check break. */

extern int BreakCheck;  /* Break check shared across routines */
extern int far int86();

/* Check break. Calls int86. */
void far CheckBreak(void)
{
    char regs[16];  /* Regs */

    if (BreakCheck) {
        (*(char *)(regs + 1)) = 11;
        int86(33, regs, regs);
    }
}
