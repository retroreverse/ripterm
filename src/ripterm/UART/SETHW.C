/* Set the port address and interrupt vectors. */

extern int PortBases[], AltPortBases[];  /* Used together in BindUart */
extern int PortVectors[], AltVectors[];  /* Used together in BindUart */
extern int PortCount;  /* Port count shared across routines */

/* Set the port address and interrupt vectors. Called by StartPort. */
int far SetHardware(int port, int irq, int base)
{
    if (port >= 8 || port < PortCount)
        return -2;
    if (base != -1) {
        AltPortBases[port] = base;
        PortBases[port] = base;
    }
    if (irq != -1) {
        if (irq <= 7) {
            PortVectors[port] = irq + 8;
            AltVectors[port] = irq + 8;
        } else if (irq <= 15) {
            PortVectors[port] = irq + 104;
            AltVectors[port] = irq + 104;
        } else {
            return -38;
        }
    }
    return 0;
}
