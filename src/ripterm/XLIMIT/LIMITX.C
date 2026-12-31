/* Horizontal pointer range. */

extern int MouseLeft;
extern int MouseRight;
extern int MouseInstalled;
extern int far int86();

void far LimitX(int left, int right)
{
    char regs[16];

    if (MouseInstalled && (left != MouseLeft || right != MouseRight)) {
        (*(int *)regs) = 7;
        (*(int *)(regs + 4)) = left;
        (*(int *)(regs + 6)) = right;
        int86(51, regs, regs);
        MouseLeft = left;
        MouseRight = right;
    }
}
