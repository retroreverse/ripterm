/* Mouse detection. */

extern int MouseInstalled;
extern int far int86();

int far InitMouse(void)
{
    char regs[16];

    if (MouseInstalled) {
        (*(int *)regs) = 0;
        int86(51, regs, regs);
        if ((*(int *)regs) == (-1)) {
            MouseInstalled = 1;
            return 1;
        }
    }
    MouseInstalled = 0;
    return 0;
}
