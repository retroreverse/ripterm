/* Has windows. */

extern int WindowsFlag;  /* Referenced by HasWindows */
extern int far int86();

/* Test for windows. Return WindowsFlag. */
int far HasWindows(void)
{
    int value;
    char regs[16];  /* Regs */

    if (WindowsFlag < 0) {
        (*(int *)regs) = 5632;
        int86(47, regs, regs);
        value = (*(unsigned char *)regs);
        if (!value || value == 128 || value == 1 || value == 255) {
            WindowsFlag = 0;
        } else {
            WindowsFlag = 1;
        }
    }
    return WindowsFlag;
}
