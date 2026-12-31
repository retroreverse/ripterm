/* Has desq view. */

extern int DesqViewFlag;  /* Referenced by HasDesqView */
extern int far int86();

/* Test for desq view. Return DesqViewFlag. */
int far HasDesqView(void)
{
    char regs[16];  /* Regs */

    if (DesqViewFlag == (-1)) {
        (*(int *)regs) = 11009;
        (*(char *)(regs + 5)) = 68;
        (*(char *)(regs + 4)) = 69;
        (*(char *)(regs + 7)) = 83;
        (*(char *)(regs + 6)) = 81;
        int86(33, regs, regs);
        if ((*(int *)regs) == 11009) {
            DesqViewFlag = 1;
        } else {
            DesqViewFlag = 0;
        }
    }
    return DesqViewFlag;
}
