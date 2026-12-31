/* Mouse driver service. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far int86();

/* Call mouse. Calls int86. */
void far MouseCall(int service)
{
    char regs[16];  /* Regs */

    if (MouseInstalled) {
        (*(int *)regs) = service;
        int86(51, regs, regs);
    }
}
