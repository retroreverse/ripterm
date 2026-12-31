/* Attach the interrupt handler and set the FIFO trigger. */

typedef struct Uart {
    struct Uart far *next;  /* Link to the next entry */
    void far *handler;  /* Handler */
    int tag, base, head, tail, vector, status;  /* Record tag, Base address, Queue head, Queue tail, Vector, Operation status */
    int mask, ready, paused, fifo, burst, trigger;  /* Bit selection mask, Ready, Paused, FIFO, Burst, Trigger */
    char input[4096];  /* Input buffer */
} Uart;

typedef struct {
    Uart far *uart;  /* Serial controller state */
    void far *driver;  /* Driver */
    int number, error;  /* Entry number, Error code */
    long timeout;  /* Timeout limit */
    unsigned count;  /* Element count */
} Port;

extern int far PortIn();
extern void far PortOut();

extern int PortBases[], AltPortBases[], PortVectors[], AltVectors[];  /* Used together in BindUart */
extern int FifoMode, TriggerLevel, PortCount;  /* Used together in BindUart */
extern int far DosEnvironment();

/* Local call target for BCC. The object joiner resolves CopyRing in its own module. */
int far CopyRing(Port far *port, long baud, char parity, int bits, int stops)
{
}

/* Local call target for BCC. The object joiner resolves HookUart in its own module. */
int far HookUart() { }

/* Attach the interrupt handler and set the FIFO trigger. Uses DosEnvironment and PortIn. */
int far BindUart(Port far *port, long baud, char parity, int bits, int stops)
{
    int number, result;  /* Entry number, Result from HookUart */
    Uart far *uart = port->uart;  /* Passed to HookUart */

    uart->tag = 16634;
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
