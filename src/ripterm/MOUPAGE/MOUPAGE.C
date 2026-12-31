/* Pointer display page. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far int86();

/* Handle mouse page. Calls int86. */
void far MousePage(int page)
{
    char regs[16];  /* Regs */

    if (MouseInstalled) {
        (*(int *)regs) = 29;
        (*(int *)(regs + 2)) = page;
        int86(51, regs, regs);
    }
}
