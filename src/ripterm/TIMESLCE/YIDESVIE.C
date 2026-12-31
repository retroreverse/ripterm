/* Yield desq view. */

extern int far int86();

int far HasDesqView() { }

void far YieldDesqView(void)
{
    char regs[16];

    if (HasDesqView()) {
        (*(int *)regs) = 4096;
        int86(21, regs, regs);
    }
}
