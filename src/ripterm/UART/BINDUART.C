/* Attach the interrupt handler and set the FIFO trigger. */

typedef struct Uart {
    struct Uart far *next;
    void far *handler;
    int tag, base, head, tail, vector, status;
    int mask, ready, paused, fifo, burst, trigger;
    char input[4096];
} Uart;

typedef struct {
    Uart far *uart;
    void far *driver;
    int number, error;
    long timeout;
    unsigned count;
} Port;

extern int far PortIn();
extern void far PortOut();

extern int PortBases[], AltPortBases[], PortVectors[], AltVectors[];
extern int FifoMode, TriggerLevel, PortCount;
extern int far DosEnvironment();

int far CopyRing(Port far *port, long baud, char parity, int bits, int stops)
{
}

int far HookUart() { }

int far BindUart(Port far *port, long baud, char parity, int bits, int stops)
{
    int number, result;
    Uart far *uart = port->uart;

    uart->tag = 0x40fa;
    number = port->number;
    uart->status = 0;
    uart->mask = 0;
    if (DosEnvironment()) {
        if (number > 7 || number < PortCount)
            return -2;
        uart->base = AltPortBases[number];
        uart->vector = AltVectors[number];
    } else {
        if (number > 3 || number < PortCount)
            return -2;
        uart->base = PortBases[number];
        uart->vector = PortVectors[number];
    }
    uart->head = 0;
    uart->tail = 0;
    PortOut(uart->base + 1, 0);
    result = HookUart(uart);
    if (result < 0)
        return result;
    CopyRing(port, baud, parity, bits, stops);
    PortOut(uart->base + 4, 11);
    uart->fifo = 0;
    uart->burst = 0;
    uart->trigger = 0;
    if (FifoMode) {
        PortOut(uart->base + 2, FifoMode);
        if ((PortIn(uart->base + 2) & 0xc0) == 0xc0) {
            uart->fifo = 1;
            uart->burst = TriggerLevel;
            switch (FifoMode) {
            case 1:
                uart->trigger = 1;
                break;
            case 65:
                uart->trigger = 4;
                break;
            case 129:
                uart->trigger = 8;
                break;
            case 193:
                uart->trigger = 14;
                break;
            }
        } else {
            PortOut(uart->base + 2, 0);
        }
    }
    PortIn(uart->base + 5);
    PortOut(uart->base + 1, 1);
    return 0;
}
