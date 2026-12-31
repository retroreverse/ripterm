/* Vertical pointer range. */

extern int MouseTop;  /* Shared by GetBounds and LimitY */
extern int MouseBottom;  /* Shared by GetBounds and LimitY */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far int86();

/* Handle limit y. Calls int86. */
void far LimitY(int top, int bottom)
{
    char regs[16];  /* Regs */

    if (MouseInstalled && (top != MouseTop || bottom != MouseBottom)) {
        (*(int *)regs) = 8;
        (*(int *)(regs + 4)) = top;
        (*(int *)(regs + 6)) = bottom;
        int86(51, regs, regs);
        MouseTop = top;
        MouseBottom = bottom;
    }
}
