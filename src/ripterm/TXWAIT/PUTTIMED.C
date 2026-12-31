/* Wait up to thirty seconds to send a character. */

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
extern char TxwaitFmtDSecLeftWritechar[];

int PutTimed(Transfer *xfer, int ch)
{
    Port *port = xfer->port;
    long deadline;
    int flags = port->flags;
    int warning;
    register int status, left;

    deadline = Millis() + 30000L;
    warning = 25;
    for (;;) {
        status = port->put(port, ch);
        if (!status)
            return status;
        left = deadline - Millis();
        if (status == -9 || status == -36) {
            if (left <= 0) {
                XferLog(xfer, TxwaitTxtTimeoutErrorSendin);
                xfer->error = -615;
                return status;
            }
            port->flags = flags;
        } else if (status < 0) {
            XferLog(xfer, TxwaitFmtErrorDSendingBuffe, status);
            xfer->error = -615;
            return status;
        }
        if (AbortXfer(xfer))
            return xfer->error;
        if ((status = IdleHook(port)) < 0) {
            xfer->error = -615;
            return status;
        }
        if (left / 1000 <= warning) {
            XferLog(xfer, TxwaitFmtDSecLeftWritechar, left / 1000);
            warning -= 5;
        }
    }
}
