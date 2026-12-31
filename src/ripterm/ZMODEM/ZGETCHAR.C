/* Read a header character, skipping flow control. */

typedef struct {
    char settings[40];
    void *port;
    long count;
    int error;
} Transfer;

extern int RxEmpty(void *);
extern int AbortXfer(Transfer *);
extern int GetTimed(void *, long);

int ZGetChar(Transfer *xfer)
{
    int ch;

    for (;;) {
        if (RxEmpty(xfer->port) && AbortXfer(xfer))
            return xfer->error;
        ch = GetTimed(xfer->port, 2500L);
        if (ch >= 0) {
            ch &= 127;
            if (ch == 19 || ch == 17)
                continue;
        }
        return ch;
    }
}
