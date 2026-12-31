/* Yield desq view. */

extern int far int86();

/* Local call target for BCC. The object joiner resolves HasDesqView in its own module. */
int far HasDesqView() { }

/* Yield desq view. Calls HasDesqView. */
void far YieldDesqView(void)
{
    char regs[16];  /* Regs */

    if (HasDesqView()) {
        (*(int *)regs) = 4096;
        int86(21, regs, regs);
    }
}
