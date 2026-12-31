/* Set the port address and interrupt vectors. */

extern int PortBases[], AltPortBases[];
extern int PortVectors[], AltVectors[];
extern int PortCount;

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
