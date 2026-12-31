/* Vertical pointer range. */

extern int MouseTop;
extern int MouseBottom;
extern int MouseInstalled;
extern int far int86();

void far LimitY(int top, int bottom)
{
    char regs[16];

    if (MouseInstalled && (top != MouseTop || bottom != MouseBottom)) {
        (*(int *)regs) = 8;
        (*(int *)(regs + 4)) = top;
        (*(int *)(regs + 6)) = bottom;
        int86(51, regs, regs);
        MouseTop = top;
        MouseBottom = bottom;
    }
}
