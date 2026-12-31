/* Advertise packet limits and quoting conventions. */

/* Advertise packet limits and quoting conventions. Called by KInitAck and KSend. */
int far KInitParams(char far *transfer, char far *buffer)
{
    (*(char far *)buffer) = 126;
    (*(char far *)(buffer + 1)) = 42;
    (*(char far *)(buffer + 2)) = 32;
    (*(char far *)(buffer + 3)) = 64;
    (*(char far *)(buffer + 4)) = 45;
    (*(char far *)(buffer + 5)) = 35;
    (*(char far *)(buffer + 6)) = (*(char far *)(transfer + 79));
    (*(char far *)(buffer + 7)) = 49;
    if ((*(char far *)(transfer + 80)) != 0) {
        (*(char far *)(buffer + 8)) = (*(char far *)(transfer + 82));
    } else {
        (*(char far *)(buffer + 8)) = 32;
    }
    (*(char far *)(buffer + 9)) = 40;
    return 10;
}
