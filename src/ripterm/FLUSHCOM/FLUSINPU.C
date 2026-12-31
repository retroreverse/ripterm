/* Drain the receive queue in blocks. */

typedef struct Port {
    char header[16];  /* Header */
    int pending;  /* Pending */
    char control[64];  /* Control */
    int(far *read)();  /* Read callback */
} Port;

/* Drain the receive queue in blocks. Calls read. */
int far FlushInput(Port far *port)
{
    char buffer[64];  /* Working storage */
    int status;  /* Value returned to the caller */

    do {
        status = port->read(port, buffer, sizeof buffer);
        if (status < 0 && status != -8)
            return status;
        else if (!port->pending)
            return 0;
    } while (1);
}
