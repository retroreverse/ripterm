/* Look up the port address and interrupt line. */

extern int PortBases[], AltPortBases[];  /* Used together in BindUart */
extern int PortVectors[], AltVectors[];  /* Used together in BindUart */
extern int PortCount;  /* Port count shared across routines */
extern int far DosEnvironment();

/* Look up the port address and interrupt line. Calls DosEnvironment. */
int far GetHardware(int port, int far *irq, int far *base)
{
    if (port >= 8 || port < PortCount)
        return -2;
    if (base) {
        if (DosEnvironment())
            *base = AltPortBases[port];
        else
            *base = PortBases[port];
    }
    if (irq) {
        if (DosEnvironment())
            *irq = AltVectors[port];
        else
            *irq = PortVectors[port];
        if (*irq > 15)
            *irq -= 104;
        else if (*irq >= 8)
            *irq -= 8;
    }
    return 0;
}
