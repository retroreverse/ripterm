/* Take a character from the input ring. */

typedef struct {
    int control[5], base;
    int head, tail, status[2], mask, flags, paused;
    int state[3];
    char input[4096];
} Uart;

extern int far PortIn();
extern void far PortOut();

int far ReadBuffer(Uart far * far *port)
{
    int count;
    Uart far *uart = *port;
    int ch;

    count = uart->head - uart->tail;
    if (count < 0)
        count += 4096;
    if (!count)
        return -8;
    if (count == 1024 && !uart->paused) {
        count = PortIn(uart->base + 4);
        count |= uart->mask;
        PortOut(uart->base + 4, count);
    }
    ch = uart->input[uart->tail++] & 255;
    uart->tail &= 4095;
    return ch;
}
