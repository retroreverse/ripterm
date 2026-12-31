/* Read pending characters and restart input at the low mark. */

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

/* Read pending characters and restart input at the low mark. */
int far InitUart(Port far *port, char far *data, unsigned size)
{
    int count, control;  /* Element count, Result from PortIn */
    Uart far *uart = port->uart;  /* Serial controller state */

    port->count = 0;
    if (!data)
        return port->error = -7;
    count = uart->head - uart->tail;
    if (count < 0)
        count += 4096;
    while (port->count < size) {
        if (!count)
            return -8;
        data[port->count++] = uart->input[uart->tail++] & 255;
        uart->tail &= 4095;
        if (--count == 1024 && !uart->paused) {
            control = PortIn(uart->base + 4);
            control |= uart->mask;
            PortOut(uart->base + 4, control);
        }
    }
    return 0;
}
