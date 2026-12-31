/* Receive and check a Kermit packet. */

extern int far AbortXfer();
extern int far GetTimed();
extern int far KChecksum();

/* Receive and check a Kermit packet. Uses GetTimed and KChecksum. */
char far KGetPacket(char far *transfer)
{
    int i;
    int temp;

    i = (*(signed char far *)(transfer + 73));
    do {
        temp = GetTimed((*(long far *)(transfer + 40)), 1000L);
        if (AbortXfer(transfer)) {
            return (char)65;
        }
        if (temp == 1) {
            goto resume;
        }
    } while (temp >= 0 || --i);
    return (char)84;
resume:;
    (*(char far *)(*(char far * far *)(transfer + 32))) = 1;
    i = 1;
    do {
        temp = GetTimed((*(long far *)(transfer + 40)), 1000L);
        if (temp < 0) {
            return (char)84;
        }
        (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (*(char
            *)(char *)&temp);
        i++;
        if (temp == 13) {
        resume2:;
            (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = 0;
            goto resume3;
        }
    } while (i <= 1 || ((*(signed char far *)((*(char far * far *)(transfer +
        32)) + 1)) - 31) >= i);
    goto resume2;
resume3:;
    (*(int far *)(transfer + 50)) = (*(signed char far *)((*(char far * far
        *)(transfer + 32)) + 1)) - 35;
    (*(int far *)(transfer + 52)) = ((*(char far * far *)(transfer +
        32))[(*(int far *)(transfer + 50)) + 4]) - 32;
    (*(int far *)(transfer + 54)) = (*(signed char far *)((*(char far * far
        *)(transfer + 32)) + 2)) - 32;
    (*(char far * far *)(transfer + 32))[(*(int far *)(transfer + 50)) + 4] =
        0;
    if ((KChecksum((*(char far * far *)(transfer + 32)) + 1)) != (*(int far
        *)(transfer + 52))) {
        return (char)81;
    }
    if (AbortXfer(transfer)) {
        return (char)65;
    }
    return (*(char far *)((*(char far * far *)(transfer + 32)) + 3));
}
