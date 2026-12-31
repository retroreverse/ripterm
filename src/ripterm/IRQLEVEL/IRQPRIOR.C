/* Set the lowest priority on the interrupt controller. */

extern int far PortOut();

/* Set the lowest priority on the interrupt controller. Calls PortOut. */
int far IrqPriority(int irq)
{
    if (irq < 0 || irq > 7) {
        return -7;
    }
    PortOut(32, irq + 192);
    return 0;
}
