/* Retry a partial port write for up to one minute. */

typedef struct Port {
    char driver[10];
    int flags;
    char queue[4];
    int sent;
    char input[8];
    int (*put)(struct Port *, int);
    char output[48];
    int (*write)(struct Port *, char *, int);
} Port;

typedef struct {
    char files[40];
    Port *port;
    int escape, count, error;
} Transfer;

extern long Millis(void);
extern int AbortXfer(Transfer *);
extern int (*IdleHook)(Port *);
extern void XferLog(Transfer *, char *, ...);
extern char TxwaitTxtTimeoutErrorSendin[], TxwaitFmtErrorDSendingBuffe[];
extern char TxwaitFmtDSecCompleteWriteb[];

int WriteTimed(Transfer *xfer, char *data, int count)
{
    int sent;
    long left, deadline;
    Port *port = xfer->port;
    int flags, warning = 55;
    int status;

    deadline = Millis() + 60000L;
    sent = 0;
    flags = port->flags;
    for (;;) {
        status = port->write(port, data, count);
        sent += port->sent;
        count = count - port->sent;
        data += port->sent;
        port->sent = sent;
        left = deadline - Millis();
        if (status == -9 || status == -36) {
            if (left <= 0) {
                XferLog(xfer, TxwaitTxtTimeoutErrorSendin);
                xfer->error = -612;
                return status;
            }
            port->flags = flags;
        } else if (status < 0) {
            XferLog(xfer, TxwaitFmtErrorDSendingBuffe, status);
            xfer->error = -612;
            return status;
        }
        if (!count)
            return 0;
        if (AbortXfer(xfer))
            return -16;
        if ((status = IdleHook(port)) < 0) {
            xfer->error = -615;
            return status;
        }
        if (left / 1000 <= warning) {
            XferLog(xfer, TxwaitFmtDSecCompleteWriteb, (int)(left / 1000));
            warning -= 5;
        }
    }
}
