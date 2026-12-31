/* Find IRQ. */

extern char far IrqTable[];  /* IRQ table shared across routines */
extern char far IrqVector[];  /* IRQ vector shared across routines */

/* Find IRQ. Called by HookUart and RestoreUart. */
long far FindIrq(int vector)
{
    int i;

    i = 0;
    do {
        if ((*(int *)&IrqVector[i * 42]) == vector) {
            return &IrqTable[i * 42];
        }
        i++;
    } while (i < 8);
    return 0L;
}
