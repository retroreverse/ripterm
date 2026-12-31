/* Drain the receive queue in blocks. */

typedef struct Port {
    char header[16];
    int pending;
    char control[64];
    int(far *read)();
} Port;

int far FlushInput(Port far *port)
{
    char buffer[64];
    int status;

    do {
        status = port->read(port, buffer, sizeof buffer);
        if (status < 0 && status != -8)
            return status;
        else if (!port->pending)
            return 0;
    } while (1);
}
