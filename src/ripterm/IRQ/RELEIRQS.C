/* Release irqs. */

extern char far IrqVector[];  /* IRQ vector shared across routines */
extern int far ClosePorts();
extern int far RemoveIrq();

/* Release IRQs. Calls ClosePorts and RemoveIrq. */
void far ReleaseIrqs(void)
{
    int i;

    ClosePorts();
    i = 7;
    for (; i >= 0; i--) {
        if ((*(int *)&IrqVector[i * 42])) {
            RemoveIrq((*(int *)&IrqVector[i * 42]));
        }
    }
}
