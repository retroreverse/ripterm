/* Mouse driver service. */

extern int MouseInstalled;
extern int far int86();

void far MouseCall(int service)
{
    char regs[16];

    if (MouseInstalled) {
        (*(int *)regs) = service;
        int86(51, regs, regs);
    }
}
