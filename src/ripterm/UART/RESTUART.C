/* Unlink the port from its interrupt chain. */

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

typedef struct {
    char info[16];
    Uart far *first;
    void far *handler;
} Irq;

extern Irq far * far FindIrq();
extern int far RemoveIrq();
extern void far IrqOn();
extern void far IrqOff();

int far RestoreUart(Uart far *uart)
{
    Irq far *irq;
    Uart far *prev, far *next;

    if (!uart->base)
        return -6;
    PortOut(uart->base + 1, 0);
    uart->base = 0;
    irq = FindIrq(uart->vector);
    if (irq) {
        prev = irq->first;
        if (prev->tag != 0x40fa)
            return -38;
        {
            next = prev->next;
            if (prev == uart) {
                if (!uart->next)
                    return RemoveIrq(uart->vector);
                IrqOff();
                irq->first = uart->next;
                irq->handler = uart->handler;
                IrqOn();
                return 0;
            }
            do {
                if (next == uart) {
                    IrqOff();
                    prev->next = uart->next;
                    prev->handler = uart->handler;
                    IrqOn();
                    return 0;
                }
                prev = next;
                next = next->next;
            } while (next);
        }
    }
    return -38;
}
