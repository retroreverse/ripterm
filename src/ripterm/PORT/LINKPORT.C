/* Link a port into the active list and install default handlers. */

#include <dos.h>

typedef int(far *Handler)();
typedef struct Port {
    long id;
    struct Port far *next;
    char state[6];
    int error;
    int flags;
    Handler enable, disable, status, close, command;
    Handler inReady, outReady, inEmpty, outEmpty, carrier;
    Handler inCount, outCount, inSize, outSize, reset;
    Handler read, write, dump, getStatus, start, stop, flush, pause,
        clearError;
    long user;
} Port;

extern unsigned PortList, PortListSeg;
extern int PortCleanup;
extern int far atexit();
extern int far NoControl();
extern int far NoStatus();
extern int far NoCommand();
extern int far NoCount();
extern int far NoRequest();
extern int far NoDump();
extern int far ClosePort();
extern int far ClearPortError();
extern int far ClosePorts();

void far LinkPort(Port far *port)
{
    if (!PortCleanup) {
        atexit(ClosePorts);
        PortCleanup = 1;
    }
    (void)port->next;
    port->next = MK_FP(PortListSeg, PortList);
    _AX = FP_SEG(port);
    _DX = FP_OFF(port);
    PortListSeg = _AX;
    PortList = _DX;
    port->error = 0;
    port->user = 0L;
    port->enable = NoControl;
    port->disable = NoControl;
    port->status = NoStatus;
    port->close = ClosePort;
    port->command = NoCommand;
    port->inReady = NoStatus;
    port->inEmpty = NoStatus;
    port->outReady = NoStatus;
    port->outEmpty = NoStatus;
    port->carrier = NoStatus;
    port->inCount = NoCount;
    port->outCount = NoCount;
    port->inSize = NoCount;
    port->outSize = NoCount;
    port->reset = NoControl;
    port->read = NoRequest;
    port->write = NoRequest;
    port->dump = NoDump;
    port->getStatus = NoStatus;
    port->stop = NoControl;
    port->start = NoControl;
    port->flush = NoControl;
    port->pause = NoStatus;
    port->clearError = ClearPortError;
}
