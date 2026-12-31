/* Take a character from the input ring. */

typedef struct {
    int control[5], base;  /* Control, Base address */
    int head, tail, status[2], mask, flags, paused;  /* Queue cursors and flow control state */
    int state[3];  /* State */
    char input[4096];  /* Input buffer */
} Uart;

extern int far PortIn();
extern void far PortOut();

/* Take a byte from the circular receive queue, returning -8 when empty. */
int far ReadBuffer(Uart far * far *port)
{
    int count;  /* Result from PortIn */
    Uart far *uart = *port;  /* Serial controller state */
    int ch;  /* Value returned to the caller */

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
