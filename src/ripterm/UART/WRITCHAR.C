/* Wait for the transmitter and send one character. */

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

/* Wait for the transmitter and send one character. Calls PortIn and PortOut. */
int far WriteChar(Port far *port, int ch)
{
    int status;  /* Result from PortIn */
    Uart far *uart = port->uart;  /* Serial controller state */
    int modem;  /* Result from PortIn */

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
