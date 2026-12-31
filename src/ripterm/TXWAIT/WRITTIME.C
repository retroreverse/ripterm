/* Retry a partial port write for up to one minute. */

typedef struct Port {
    char driver[10];  /* Driver */
    int flags;  /* Option bits */
    char queue[4];  /* Queue */
    int sent;  /* Sent */
    char input[8];  /* Input buffer */
    int (*put)(struct Port *, int);  /* Put callback */
    char output[48];  /* Output buffer */
    int (*write)(struct Port *, char *, int);  /* Write callback */
} Port;

typedef struct {
    char files[40];  /* Files */
    Port *port;  /* Port reference */
    int escape, count, error;  /* Escape, Element count, Error code */
} Transfer;

extern long Millis(void);
extern int AbortXfer(Transfer *);
extern int (*IdleHook)(Port *);  /* Idle hook shared across routines */
extern void XferLog(Transfer *, char *, ...);
extern char TxwaitTxtTimeoutErrorSendin[], TxwaitFmtErrorDSendingBuffe[];  /* Used together in PutTimed */
extern char TxwaitFmtDSecCompleteWriteb[];  /* Format template for WriteTimed */

/* Retry a partial port write for up to one minute. Uses Millis and IdleHook. */
int WriteTimed(Transfer *xfer, char *data, int count)
{
    int sent;  /* Sent */
    long left, deadline;  /* Left, Result from Millis */
    Port *port = xfer->port;  /* Passed to write */
    int flags, warning = 55;  /* Option bits, Warning */
    int status;  /* Result from IdleHook */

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
