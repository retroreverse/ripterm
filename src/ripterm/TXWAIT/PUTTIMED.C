/* Wait up to thirty seconds to send a character. */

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
extern char TxwaitFmtDSecLeftWritechar[];  /* Format template for PutTimed */

/* Wait up to thirty seconds to send a character. Uses Millis and IdleHook. */
int PutTimed(Transfer *xfer, int ch)
{
    Port *port = xfer->port;  /* Passed to put */
    long deadline;  /* Result from Millis */
    int flags = port->flags;  /* Option bits */
    int warning;  /* Warning */
    register int status, left;  /* Result from IdleHook, Left */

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
