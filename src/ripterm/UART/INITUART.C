/* Read pending characters and restart input at the low mark. */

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

int far InitUart(Port far *port, char far *data, unsigned size)
{
    int count, control;
    Uart far *uart = port->uart;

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
