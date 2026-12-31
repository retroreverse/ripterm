/* Send a buffer in bursts when the FIFO is available. */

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

/* Send a buffer in bursts when the FIFO is available. Calls PortIn and PortOut. */
int far WriteBuffer(Port far *port, char far *data, unsigned size)
{
    int status, burst;  /* Result from PortIn, Burst */
    Uart far *uart = port->uart;  /* Serial controller state */
    int modem;  /* Result from PortIn */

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
