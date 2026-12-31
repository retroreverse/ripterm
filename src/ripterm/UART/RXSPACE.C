/* Leave one slot free to tell a full ring from an empty one. */

/* Leave one slot free to tell a full ring from an empty one. */
long far RxSpace(char far *port)
{
    int count;  /* Element count */
    char far *uart;  /* Serial controller state */

    uart = (*(char far * far *)port);
    count = (*(int far *)(uart + 12));
    count -= (*(int far *)(uart + 14));
    if (count < 0) {
        count += 4096;  /* wrap at end of queue */
    }
    return (long)(4095 - count);
}
