/* Send a buffer in bursts when the FIFO is available. */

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

int far WriteBuffer(Port far *port, char far *data, unsigned size)
{
    int status, burst;
    Uart far *uart = port->uart;
    int modem;

    port->count = 0;
    if (!data)
        return port->error = -7;
    while (port->count < size) {
        status = PortIn(uart->base + 5);
        uart->status |= status;
        if (status & 0x20) {
            modem = PortIn(uart->base + 6);
            if ((modem & uart->ready) == uart->ready) {
                if (uart->burst) {
                    burst = 16;
                    if (port->count + burst > size)
                        burst = size - port->count;
                } else {
                    burst = 1;
                }
                while (burst > 0) {
                    PortOut(uart->base, *data++ & 255);
                    port->count++;
                    burst--;
                }
            } else {
                return port->error = -36;
            }
        }
    }
    return 0;
}
