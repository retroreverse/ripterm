/* Look up the port address and interrupt line. */

extern int PortBases[], AltPortBases[];
extern int PortVectors[], AltVectors[];
extern int PortCount;
extern int far DosEnvironment();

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
