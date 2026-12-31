/* Mouse driver position. */

extern int MouseInstalled;
extern int far int86();

void far SetMousePos(int x, int y)
{
    char regs[16];

    if (MouseInstalled) {
        (*(int *)regs) = 4;
        (*(int *)(regs + 4)) = x;
        (*(int *)(regs + 6)) = y;
        int86(51, regs, regs);
    }
}
