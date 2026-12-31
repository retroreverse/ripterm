/* Hook UART. */

extern int far ReceiveIrq();
extern int far DosEnvironment();
extern int far InstallIrq();
extern long far FindIrq();
extern int far IrqOn();
extern int far IrqOff();

/* Determine the hook UART. Uses DosEnvironment and InstallIrq. */
int far HookUart(char far *port)
{
    char far *uart;  /* Result from FindIrq */
    char far *status;  /* Operation status */

    if (DosEnvironment()) {
        uart = (char far *)FindIrq((*(int far *)(port + 16)));
        if (uart) {
            status = (*(char far * far *)(uart + 16));
            if ((*(int far *)(status + 8)) != 16634) {
                return -39;
            }
            (*(long far *)port) = (*(long *)&status);
            IrqOff();
            (*(long far *)(uart + 16)) = (*(long *)&port);
            IrqOn();
            return 0;
        }
    }
    return InstallIrq((*(int far *)(port + 16)), ReceiveIrq, 0L, port, 0L, 32,
        ((*(int far *)(port + 16)) > 15 ? 160 : 0), 1 <<
        ((char)((char)((*(int far *)(port + 16)) % 8))));
}
