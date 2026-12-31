/* Horizontal pointer range. */

extern int MouseLeft;  /* Shared by GetBounds and LimitX */
extern int MouseRight;  /* Shared by GetBounds and LimitX */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far int86();

/* Handle limit x. Calls int86. */
void far LimitX(int left, int right)
{
    char regs[16];  /* Regs */

    if (MouseInstalled && (left != MouseLeft || right != MouseRight)) {
        (*(int *)regs) = 7;
        (*(int *)(regs + 4)) = left;
        (*(int *)(regs + 6)) = right;
        int86(51, regs, regs);
        MouseLeft = left;
        MouseRight = right;
    }
}
