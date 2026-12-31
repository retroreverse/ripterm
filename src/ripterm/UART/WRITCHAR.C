/* Wait for the transmitter and send one character. */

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

int far WriteChar(Port far *port, int ch)
{
    int status;
    Uart far *uart = port->uart;
    int modem;

    for (;;) {
        status = PortIn(uart->base + 5);
        uart->status |= status;
        if (status & 0x20) {
            modem = PortIn(uart->base + 6);
            if ((modem & uart->ready) == uart->ready) {
                PortOut(uart->base, ch);
                return 0;
            } else {
                return port->error = -36;
            }
        }
    }
}
