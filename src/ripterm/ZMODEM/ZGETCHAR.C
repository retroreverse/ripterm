/* Read a header character, skipping flow control. */

typedef struct {
    char settings[40];  /* Settings */
    void *port;  /* Port reference */
    long count;  /* Element count */
    int error;  /* Error code */
} Transfer;

extern int RxEmpty(void *);
extern int AbortXfer(Transfer *);
extern int GetTimed(void *, long);

/* Read a header character, skipping flow control. Uses RxEmpty and GetTimed. */
int ZGetChar(Transfer *xfer)
{
    int ch;  /* Result from GetTimed */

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
