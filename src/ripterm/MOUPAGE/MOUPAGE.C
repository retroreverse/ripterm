/* Pointer display page. */

extern int MouseInstalled;
extern int far int86();

void far MousePage(int page)
{
    char regs[16];

    if (MouseInstalled) {
        (*(int *)regs) = 29;
        (*(int *)(regs + 2)) = page;
        int86(51, regs, regs);
    }
}
