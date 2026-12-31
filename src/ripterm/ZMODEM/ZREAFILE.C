/* ZMODEM read file. */

extern unsigned far fread();
extern unsigned far fseek();
extern unsigned far EndXfer();

/* Handle the ZMODEM read file step. Calls EndXfer. */
int far ZReadFile(char far *transfer)
{
    int value;

    if ((*(int far *)(transfer + 73))) {
        (*(int far *)(transfer + 50)) = 0;
        return 1;
    }
    if ((*(unsigned int far *)(transfer + 75)) > 0) {
        value = (*(int far *)(transfer + 75)) - (*(int far *)(transfer + 77));
    } else {
        value = 1024;
    }
    if (value > 1024) {
        value = 1024;
    }
    if ((*(long far *)(transfer + 12)) >= (*(long far *)(transfer + 16))) {
        return 1;
    }
    fseek((*(long far *)(transfer + 36)), (*(long far *)(transfer + 12)), 0);
    (*(int far *)(transfer + 50)) = fread((*(long far *)(transfer + 32)), 1,
        value, (*(long far *)(transfer + 36)));
    if (!(*(int far *)(transfer + 50))) {
        (*(int far *)(transfer + 48)) = -601;
        EndXfer(transfer);
        return 1;
    }
    (*(long far *)(transfer + 12)) += (long)(*(int far *)(transfer + 50));
    (*(int far *)(transfer + 77)) += (*(int far *)(transfer + 50));
    if (!(*(int far *)(transfer + 75))) {
        if ((*(int far *)(transfer + 71)) & 2) {
            goto check;
        }
        return 1;
    }
    if ((*(unsigned int far *)(transfer + 77)) >= (*(unsigned int far
        *)(transfer + 75))) {
        return 1;
    }
check:;
    if ((*(long far *)(transfer + 12)) >= (*(long far *)(transfer + 16))) {
        return 1;
    }
    return 0;
}
