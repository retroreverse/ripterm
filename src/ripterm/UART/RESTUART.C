/* Unlink the port from its interrupt chain. */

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

typedef struct {
    char info[16];  /* Info */
    Uart far *first;  /* First */
    void far *handler;  /* Handler */
} Irq;

extern Irq far * far FindIrq();
extern int far RemoveIrq();
extern void far IrqOn();
extern void far IrqOff();

/* Unlink the port from its interrupt chain. Uses PortOut and IrqOn. */
int far RestoreUart(Uart far *uart)
{
    Irq far *irq;  /* Result from FindIrq */
    Uart far *prev, far *next;  /* Link to the preceding entry, Link to the next entry */

    if (!uart->base)
        return -6;
    PortOut(uart->base + 1, 0);
    uart->base = 0;
    irq = FindIrq(uart->vector);
    if (irq) {
        prev = irq->first;
        if (prev->tag != 16634)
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
