/* Program the baud divisor and line format. */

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
extern int far toupper();

int far CopyRing(Port far *port, long baud, char parity, int bits, int stops)
{
    int line, divisor;
    Uart far *uart = port->uart;

    if (!uart->base)
        return -6;
    if (bits < 5 || bits > 8)
        return -27;
    line = bits - 5;
    switch (toupper(parity)) {
    case 'N':
        break;
    case 'O':
        line |= 8;
        break;
    case 'E':
        line |= 24;
        break;
    case 'S':
        line |= 56;
        break;
    case 'M':
        line |= 40;
        break;
    default:
        return -26;
    }
    switch (stops) {
    case 1:
        break;
    case 2:
        line |= 4;
        break;
    default:
        return -28;
    }
    if (baud < 1 || baud > 115200L)
        return -25;
    divisor = 115200L / baud;
    PortOut(uart->base + 3, 128);
    PortOut(uart->base, divisor & 255);
    PortOut(uart->base + 1, divisor >> 8);
    PortOut(uart->base + 3, line);
    return 0;
}
