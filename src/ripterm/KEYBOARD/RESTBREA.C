/* Restore break. */

extern char OldBreak[];  /* Shared by RestoreBreak and SetBreak */
extern int far int86();

/* Restore break. Calls int86. */
void far RestoreBreak(void)
{
    char regs[16];  /* Regs */

    if ((*(int *)OldBreak) != (-1)) {
        (*(int *)regs) = 13057;
        (*(char *)(regs + 6)) = (*(char *)OldBreak);
        int86(33, regs, regs);
    }
}
