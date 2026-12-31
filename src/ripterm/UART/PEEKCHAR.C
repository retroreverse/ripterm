/* Read the next character without moving the queue tail. */

/* Read the next character without moving the queue tail. */
int far PeekChar(char far *port)
{
    int count;  /* Element count */
    char far *uart;  /* Serial controller state */
    int ch;  /* Value returned to the caller */

    uart = (*(char far * far *)port);
    count = (*(int far *)(uart + 12));
    count -= (*(int far *)(uart + 14));
    if (count < 0) {
        count += 4096;
    }
    if (!count) {
        return -8;
    }
    ch = (*(signed char far *)(uart + (*(int far *)(uart + 14)) + 32)) & 255;
    return ch;
}
